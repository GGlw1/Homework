#ifndef FIREBALL_H
#define FIREBALL_H

#include "Common.h"
#include "Resource.h"

#define FIREBALL_SPEED 30
#define FIREBALL_WIDTH 50
#define FIREBALL_HEIGHT 50
#define FIREBALL_SPAWN_X 220
#define FIREBALL_DESTROY_X 2000 

typedef struct{
    SDL_Rect pos;
} Fireball;

Fireball* Fireball_Create(int y);
bool Fireball_Update(Fireball* self); //返回true销毁
bool Fireball_Hit(Fireball* self, SDL_Rect* rect);
void Fireball_Draw(SDL_Renderer* renderer, Fireball* self);
void Fireball_Destroy(Fireball* self);

#endif //FIREBALL_H