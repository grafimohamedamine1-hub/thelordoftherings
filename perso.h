#ifndef PERSO_H
#define PERSO_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

typedef struct {
    SDL_Texture *sprite;
    SDL_Rect posScreen;
    SDL_Rect posSprite;

    int frame, nbFrames;
    int frameDelay, frameCounter;

    int vitesse;
    int isMoving;

    float velocityY;
    int onGround;

} Perso;

typedef struct {
    SDL_Texture *sprite;
    SDL_Rect posScreen;
    SDL_Rect posSprite;

    int frame, nbFrames;
    int frameDelay, frameCounter;

    int active;
    int range;
    int vitesse;

} Enigme;

// PLAYER
void initPerso(Perso *p, SDL_Renderer *r, const char *img, int x);
void afficherPerso(Perso p, SDL_Renderer *r);
void animerPerso(Perso *p);
void deplacerPerso1(Perso *p, const Uint8 *key);
void deplacerPerso2(Perso *p, const Uint8 *key);
void appliquerGravite(Perso *p);
void sauterPerso(Perso *p, Mix_Chunk *jump);

// ENEMY
void initEnigme(Enigme *e, SDL_Renderer *r, const char *img, int x, int y);
void afficherEnigme(Enigme e, SDL_Renderer *r);
void animerEnigme(Enigme *e);

// returns 1 when player is hit
int attaquerJoueur(Enigme *e, SDL_Rect joueur, Mix_Chunk *attack);

int detectCollision(SDL_Rect a, SDL_Rect b);

#endif
