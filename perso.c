#include "perso.h"
#include <stdio.h>

#define GROUND_Y 450
#define GRAVITY 0.6
#define JUMP_FORCE -12

// ================= PLAYER =================

void initPerso(Perso *p, SDL_Renderer *r, const char *img, int x) {

    SDL_Surface *s = IMG_Load(img);
    if (!s) { printf("IMG error: %s\n", IMG_GetError()); return; }

    p->sprite = SDL_CreateTextureFromSurface(r, s);
    SDL_FreeSurface(s);

    p->posScreen = (SDL_Rect){x, GROUND_Y, 128, 128};
    p->posSprite = (SDL_Rect){0,0,175,240};

    p->frame = 0;
    p->nbFrames = 4;
    p->frameDelay = 6;
    p->frameCounter = 0;

    p->vitesse = 5;
    p->isMoving = 0;

    p->velocityY = 0;
    p->onGround = 1;
}

void afficherPerso(Perso p, SDL_Renderer *r) {
    if (p.sprite)
        SDL_RenderCopy(r, p.sprite, &p.posSprite, &p.posScreen);
}

void animerPerso(Perso *p) {

    if (p->isMoving || !p->onGround) {

        p->frameCounter++;

        if (p->frameCounter >= p->frameDelay) {
            p->frameCounter = 0;
            p->frame++;

            if (p->frame >= p->nbFrames)
                p->frame = 0;
        }

        p->posSprite.x = p->frame * p->posSprite.w;
    }
}

void appliquerGravite(Perso *p) {

    p->velocityY += GRAVITY;
    p->posScreen.y += p->velocityY;

    if (p->posScreen.y >= GROUND_Y) {
        p->posScreen.y = GROUND_Y;
        p->velocityY = 0;
        p->onGround = 1;
    }
}

void sauterPerso(Perso *p, Mix_Chunk *jump) {

    if (p->onGround) {
        p->velocityY = JUMP_FORCE;
        p->onGround = 0;

        if (jump)
            Mix_PlayChannel(-1, jump, 0);
    }
}

void deplacerPerso1(Perso *p, const Uint8 *k) {

    p->isMoving = 0;
    int speed = (k[SDL_SCANCODE_LSHIFT]) ? p->vitesse * 2 : p->vitesse;

    if (k[SDL_SCANCODE_RIGHT]) { p->posScreen.x += speed; p->isMoving = 1; }
    if (k[SDL_SCANCODE_LEFT])  { p->posScreen.x -= speed; p->isMoving = 1; }
}

void deplacerPerso2(Perso *p, const Uint8 *k) {

    p->isMoving = 0;
    int speed = (k[SDL_SCANCODE_LSHIFT]) ? p->vitesse * 2 : p->vitesse;

    if (k[SDL_SCANCODE_D]) { p->posScreen.x += speed; p->isMoving = 1; }
    if (k[SDL_SCANCODE_Q]) { p->posScreen.x -= speed; p->isMoving = 1; }
}

// ================= ENEMY =================

void initEnigme(Enigme *e, SDL_Renderer *r, const char *img, int x, int y) {

    SDL_Surface *s = IMG_Load(img);
    if (!s) { printf("Enemy IMG error\n"); return; }

    e->sprite = SDL_CreateTextureFromSurface(r, s);
    SDL_FreeSurface(s);

    e->posScreen = (SDL_Rect){x,y,128,128};

    // ⚠️ must match ONE frame size
    e->posSprite = (SDL_Rect){0,0,200,200};

    e->frame = 0;
    e->nbFrames = 3;
    e->frameDelay = 8;
    e->frameCounter = 0;

    e->active = 0;
    e->range = 200;
    e->vitesse = 2;
}

void afficherEnigme(Enigme e, SDL_Renderer *r) {
    if (e.sprite)
        SDL_RenderCopy(r, e.sprite, &e.posSprite, &e.posScreen);
}

// 🔥 FIXED: ALWAYS animate (no flicker)
void animerEnigme(Enigme *e) {

    e->frameCounter++;

    if (e->frameCounter >= e->frameDelay) {
        e->frameCounter = 0;
        e->frame++;

        if (e->frame >= e->nbFrames)
            e->frame = 0;
    }

    e->posSprite.x = e->frame * e->posSprite.w;
}

int detectCollision(SDL_Rect a, SDL_Rect b) {
    return (a.x < b.x + b.w &&
            a.x + a.w > b.x &&
            a.y < b.y + b.h &&
            a.y + a.h > b.y);
}

// returns 1 when player is hit
int attaquerJoueur(Enigme *e, SDL_Rect j, Mix_Chunk *attack) {

    SDL_Rect zone = {
        e->posScreen.x - e->range,
        e->posScreen.y,
        e->posScreen.w + e->range * 2,
        e->posScreen.h
    };

    if (detectCollision(zone, j)) {

        if (!e->active && attack)
            Mix_PlayChannel(-1, attack, 0);

        e->active = 1;

        if (j.x > e->posScreen.x)
            e->posScreen.x += e->vitesse;
        else
            e->posScreen.x -= e->vitesse;

        if (detectCollision(e->posScreen, j)) {
            return 1;
        }

    } else {
        e->active = 0;

        // 🔥 FIX: reset to first frame when idle
        e->frame = 0;
        e->posSprite.x = 0;
    }

    return 0;
}
