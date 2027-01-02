#include "display.h"
#include <string.h>

bool initDisplay(SDL_Window ** window, SDL_Renderer ** renderer, SDL_WindowFlags flags, SDL_Texture ** texture){
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
        SDL_Log("Erro ao inicializar SDL3: %s", SDL_GetError());
        return false;
    }


    if(!SDL_CreateWindowAndRenderer("Janela SDL3", 640,320,flags, window, renderer)){
        SDL_Log("Erro ao criar janela/renderizador: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    *texture = SDL_CreateTexture(*renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

    if(*texture == NULL){
        SDL_Log("Erro ao criar a Textura: %s", SDL_GetError());
        SDL_DestroyRenderer(*renderer);
        SDL_DestroyWindow(*window);
        *renderer = NULL;
        *window = NULL;
        SDL_Quit();
        return false;
    }

    SDL_SetTextureScaleMode(*texture, SDL_SCALEMODE_NEAREST);
    return true;
}

void printDisplay(Emulador * param,  SDL_Texture * texture, SDL_Renderer * renderer){
    uint32_t pixelsRGBA[HEIGHT][WIDTH];
    for(int i = 0; i < HEIGHT;i++){
        for(int j = 0; j < WIDTH; j++){
            pixelsRGBA[i][j] = param->tela[i][j] ? HIGH_COLOR : LOW_COLOR;
        }
    }

    SDL_UpdateTexture(texture,NULL, pixelsRGBA, WIDTH * sizeof(uint32_t));
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
}


void keyPadProcess(Emulador * param, SDL_Event * event){
    if(event->type == SDL_EVENT_WINDOW_FOCUS_LOST){
        memset(param->teclas, false, sizeof(param->teclas));
        return;
    }

    if(event->type != SDL_EVENT_KEY_DOWN && event->type != SDL_EVENT_KEY_UP){
        return;
    }

    bool pressionado = event->key.down;

    switch (event->key.scancode){
    case SDL_SCANCODE_X:
        param->teclas[0] = pressionado;
        break;
    case SDL_SCANCODE_1:
        param->teclas[1] = pressionado;
        break;
    case SDL_SCANCODE_2:
        param->teclas[2] = pressionado;
        break;
    case SDL_SCANCODE_3:
        param->teclas[3] = pressionado;
        break;
    case SDL_SCANCODE_Q:
        param->teclas[4] = pressionado;
        break;
    case SDL_SCANCODE_W:
        param->teclas[5] = pressionado;
        break;
    case SDL_SCANCODE_E:
        param->teclas[6] = pressionado;
        break;
    case SDL_SCANCODE_A:
        param->teclas[7] = pressionado;
        break;
    case SDL_SCANCODE_S:
        param->teclas[8] = pressionado;
        break;
    case SDL_SCANCODE_D:
        param->teclas[9] = pressionado;
        break;
    case SDL_SCANCODE_Z:
        param->teclas[0xA] = pressionado;
        break;
    case SDL_SCANCODE_C:
        param->teclas[0xB] = pressionado;
        break;
    case SDL_SCANCODE_4:
        param->teclas[0xC] = pressionado;
        break;
    case SDL_SCANCODE_R:
        param->teclas[0xD] = pressionado;
        break;
    case SDL_SCANCODE_F:
        param->teclas[0xE] = pressionado;
        break;
    case SDL_SCANCODE_V:
        param->teclas[0xF] = pressionado;
        break;
    default:
        break;
    }
}

void buildSound(float * samples, double * phase){;

    for(int i = 0; i < UNIT_RATE; i++){
        samples[i] = *phase < PI ? AMPLITUDE : -AMPLITUDE;

        *phase += PHASE_STEP;

        if(*phase >= 2.0 * PI){
            *phase -= 2.0 * PI;
        }
    }
};