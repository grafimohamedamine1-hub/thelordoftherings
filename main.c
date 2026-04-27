#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include "perso.h"

#define W 800
#define H 600

void drawScore(SDL_Renderer *r, TTF_Font *f, int score) {

    if (!f) return;

    SDL_Color c = {255,255,255,255};

    char txt[50];
    sprintf(txt, "Score: %d", score);

    SDL_Surface *s = TTF_RenderText_Solid(f, txt, c);
    if (!s) return;

    SDL_Texture *t = SDL_CreateTextureFromSurface(r, s);
    SDL_Rect d = {10,10,s->w,s->h};

    SDL_RenderCopy(r, t, NULL, &d);

    SDL_FreeSurface(s);
    SDL_DestroyTexture(t);
}

int main() {

    // INIT
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    IMG_Init(IMG_INIT_PNG);

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Audio error: %s\n", Mix_GetError());
    }

    TTF_Init();

    SDL_Window *win = SDL_CreateWindow("Game",100,100,W,H,0);
    SDL_Renderer *r = SDL_CreateRenderer(win,-1,0);

    // BACKGROUND
    SDL_Surface *bg = IMG_Load("bg.png");
    if (!bg) {
        printf("BG error: %s\n", IMG_GetError());
        return 1;
    }
    SDL_Texture *bgTex = SDL_CreateTextureFromSurface(r,bg);
    SDL_FreeSurface(bg);

    // 🔊 SOUND EFFECTS
    Mix_Chunk *jump = Mix_LoadWAV("jump.wav");
    if (!jump) printf("Jump error: %s\n", Mix_GetError());

    Mix_Chunk *attack = Mix_LoadWAV("attack.wav");
    if (!attack) printf("Attack error: %s\n", Mix_GetError());

    // 🎵 MUSIC (FIXED)
    Mix_Music *music = Mix_LoadMUS("music.mp3");

    if (!music) {
        printf("Music error: %s\n", Mix_GetError());
    } else {
        Mix_VolumeMusic(64); // volume (0-128)
        Mix_PlayMusic(music, -1); // loop forever
    }

    // FONT
    TTF_Font *font = TTF_OpenFont("font.ttf", 24);
    if (!font) printf("Font error: %s\n", TTF_GetError());

    int score = 0;
    Uint32 lastHit = 0;

    Perso p1,p2;
    Enigme e;

    initPerso(&p1,r,"player.png",100);
    initPerso(&p2,r,"player.png",500);
    initEnigme(&e,r,"enemy.png",300,450);

    int run=1;
    SDL_Event ev;

    while(run){

        while(SDL_PollEvent(&ev)){
            if(ev.type==SDL_QUIT) run=0;

            if(ev.type==SDL_KEYDOWN){
                if(ev.key.keysym.sym==SDLK_SPACE)
                    sauterPerso(&p1,jump);
                if(ev.key.keysym.sym==SDLK_z)
                    sauterPerso(&p2,jump);
            }
        }

        const Uint8 *k = SDL_GetKeyboardState(NULL);

        deplacerPerso1(&p1,k);
        deplacerPerso2(&p2,k);

        appliquerGravite(&p1);
        appliquerGravite(&p2);

        if (attaquerJoueur(&e,p1.posScreen,attack) ||
            attaquerJoueur(&e,p2.posScreen,attack)) {

            if(SDL_GetTicks() - lastHit > 500){
                score += 20;
                lastHit = SDL_GetTicks();
            }
        }

        animerPerso(&p1);
        animerPerso(&p2);
        animerEnigme(&e);

        SDL_RenderClear(r);
        SDL_RenderCopy(r,bgTex,NULL,NULL);

        afficherPerso(p1,r);
        afficherPerso(p2,r);
        afficherEnigme(e,r);

        drawScore(r,font,score);

        SDL_RenderPresent(r);
        SDL_Delay(16);
    }

    // CLEANUP
    Mix_FreeChunk(jump);
    Mix_FreeChunk(attack);
    Mix_FreeMusic(music);
    Mix_CloseAudio();

    return 0;
}
