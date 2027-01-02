#include <stdio.h>
#include "../lib/Emulador.h"
#include "../lib/display.h"

int main(int argc, char *argv[]){
    if(argc != 2){
        if(argc > 2){
            printf("Muitos argumentos\n");
        } else{
            printf("Poucos argumentos\n");
        }
        printf("Numero de argumentos: %d\n", argc);
        return 1;
    } 

    FILE * arquivo = fopen(argv[1], "rb");
    SDL_Window *window = NULL;
    SDL_Renderer * renderer = NULL;
    SDL_Texture * textura = NULL;
    SDL_WindowFlags flag = 0;
    SDL_Event event;

    Emulador emu;
    initEmulator(&emu);

    if(arquivo == NULL){
        printf("Erro ao abrir\n");
        return 1; 
    }

    fseek(arquivo, 0, SEEK_END);

    long unsigned int tamanho = ftell(arquivo);

    if(tamanho == -1UL){
        printf("Erro ao ler o tamanho\n");
        fclose(arquivo);
        return 1;
    }

    if(tamanho > 3584){
        printf("Arquivo muito Grande\n");
        fclose(arquivo);
        return 1;
    }

    if(!initDisplay(&window, &renderer, flag, &textura)){
        printf("ERRO AO INICIAR O DISPLAY");
        return 1;
    }

    const SDL_AudioSpec audioSpec = {
        SDL_AUDIO_F32,
        1,
        44100
    };

    SDL_AudioStream * audioStream = SDL_OpenAudioDeviceStream(
        SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
        &audioSpec,
        NULL,
        NULL
    );

    if(audioStream == NULL){
        printf("ERRO AO INICIAR O AUDIO: %s", SDL_GetError());
    } else{
        SDL_ResumeAudioStreamDevice(audioStream);
    }

    // int conf = 0;

    // printf("Escolha a configuração que quer rodar o emulador(padrão 1):\n");
    // printf("1. Antiga\n");
    // printf("2. Recente\n");
    // scanf("%d", &conf);
    // getchar();

    // if(conf > 2 || conf <= 0){
    //     printf("Opção inválida, selecionado opção 1");
    //     conf = 1;
    // }

    // emu.legacy_mode = conf == 1 ? true : false;
    
    emu.legacy_mode = true;
    
    double phase = 0.0;
    float samples[UNIT_RATE];
    char  comando[50]; 
    uint16_t opcode = 0x0;
    uint8_t nibble[4];
    uint16_t sysCountStamp = 0x0;
    ExecuteStatus execStatus = OK;

    
    
    fseek(arquivo, 0, SEEK_SET);
    if(fread(&emu.memoria[START_ADDR], 1 , tamanho, arquivo) == tamanho){
        bool error = false;
        emu.memoria[0x1FF] = 1;
        int n = emu.legacy_mode ? 50 : 10;
        double timerAccumulator = 0.0;
        uint64_t previousCounter = SDL_GetPerformanceCounter();
        const double freq = (double)SDL_GetPerformanceFrequency();
        const double timerPeriod  = 1.0/60.0;  
        while(!error && emu.running){
            // printStatus(&emu);
            while (SDL_PollEvent(&event)){
                if(event.type == SDL_EVENT_QUIT){
                    stopEmulator(&emu);
                }
                keyPadProcess(&emu, &event);
            }
            
            uint64_t frameStart = SDL_GetPerformanceCounter();
            for(int i = 0; i < n; i++){
                execStatus = OK;
                runEmulator(&emu, comando, &opcode, nibble, &sysCountStamp, &execStatus, &error);

                if(execStatus == WAITING_FOR_KEY){
                    break;
                }
                if(emu.legacy_mode){
                    if(error || execStatus == DRAW_EXECUTED){
                        break;
                    }
                } else{
                    if(error){
                        break;
                    }
                }
            }

            if(audioStream != NULL){
                if(emu.ST > 0){
                    buildSound(samples, &phase);
                    if(!SDL_PutAudioStreamData(audioStream, samples, sizeof(samples))){
                        SDL_Log("Falha ao enviar áudio: %s", SDL_GetError());
                    }
    
                } else{
                    SDL_ClearAudioStream(audioStream);
                }
            }

            printDisplay(&emu, textura, renderer);
            uint64_t frameEnd = SDL_GetPerformanceCounter();
            double frameTime = (double)(frameEnd - frameStart) / freq;

            if(frameTime < timerPeriod){
                double timeLeft = timerPeriod - frameTime;
                SDL_DelayNS((Uint64)(timeLeft * 1e9));
            }

            uint64_t now = SDL_GetPerformanceCounter();
            double elapsed = (double)(now - previousCounter)/freq;
            previousCounter = now;
            timerAccumulator += elapsed;


            while(timerAccumulator >= timerPeriod){
                decTimers(&emu);
                timerAccumulator -= timerPeriod;
            }

            if(!emu.running){
                printf("\nEmulador finalizado\n");
                break;
            }
        }
        
    } else{
        printf("erro na leitura do arquivo");
    }

    fclose(arquivo);
    SDL_DestroyWindow(window);
    SDL_DestroyAudioStream(audioStream);
    SDL_Quit();
    return 0;
}
