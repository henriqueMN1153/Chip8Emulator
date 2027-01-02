#ifndef DISPLAY
#define DISPLAY 

#define HIGH_COLOR 0xFFFFFFF
#define LOW_COLOR 0x1E1E28FF

#define SAMPLE_RATE 44100
#define TONE_HZ 440.0
#define AMPLITUDE 0.18f
#define PI 3.14159265358979323846
#define UNIT_RATE 735
#define PHASE_STEP  (2.0 * PI * TONE_HZ / SAMPLE_RATE)

#include "Emulador.h"
#include<SDL3/SDL.h>
#include<stdbool.h>

bool initDisplay(SDL_Window ** window, SDL_Renderer ** renderer, SDL_WindowFlags flags, SDL_Texture ** texture);
void printDisplay(Emulador * param,  SDL_Texture * texture, SDL_Renderer * renderer);
void keyPadProcess(Emulador * param, SDL_Event * event);
void buildSound(float * samples, double * phase);

#endif // !DISPLAY