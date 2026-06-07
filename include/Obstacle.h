#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "Common.h"
#include "Resource.h"
#include "Dino.h"


typedef struct {
    SDL_Texture* texture;
    SDL_Rect pos;
    SDL_Rect collision_box;
    int speed_x, speed_y;
    int health;
    bool animated;  //鸟翅膀动画
    bool is_energy;
} Obstacle;

Obstacle* Obstacle_Create(SDL_Texture* texture, SDL_Rect pos, SDL_Rect collision_box,
                          int speed_x, int speed_y, int health);

void Obstacle_Check_HitDino(Obstacle* self);
void Obstacle_Move_Out_Of_Screen(Obstacle* self);
void Obstacle_Update(Obstacle* self);
void Obstacle_Draw(SDL_Renderer* renderer, Obstacle* self, int speed);
void Obstacle_Destroy(Obstacle* self);
Obstacle* Obstacle_Spawn(SDL_Renderer* renderer, int index, int x, int y, int set_speed);

#endif //OBSTACLE_H