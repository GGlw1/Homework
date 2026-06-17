#ifndef DINO_BACK_GROUND_H
#define DINO_BACK_GROUND_H

#include "Common.h"
#include "Resource.h"

typedef struct {
    SDL_Rect Dest1;
    SDL_Rect Dest2;
    int SpeedMultiplier;//速度
    SDL_Texture *Text;
} Background;

Background *Background_Create(int index, float SpeedMultiplier);

void Background_Update(Background *self, float base_speed);

void Background_Draw(SDL_Renderer *renderer, Background *self);

void Destroy_Background(Background *self);

#endif //DINO_BACK_GROUND_H