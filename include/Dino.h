#ifndef DINO_H
#define DINO_H

#include "Common.h"
#include "Resource.h"
#include <SDL2/SDL_mixer.h>

#define GROUND_HEIGHT           500
#define JUMP_VELOCITY           1840
#define FALL_VELOCITY           -1840
#define GRAVITY                 80
#define GOD_MODE_DURATION       180
#define HURT_FLASH_DURATION     60
#define GOD_MODE_FLASH_RATE     8
#define HURT_FLASH_RATE         4

typedef struct {
    //状态
    bool IsSprint;
    bool IsInAir;
    bool Failed;
    bool After_Hit;     //是否在受伤无敌状态
    bool God_Mode;

    //计时器
    int God_Mode_Timer;
    int Hurt_Flash_Timer;

    //属性
    int Velocity;            //垂直速度
    SDL_Rect Pos;            //恐龙位置
    SDL_Rect Collision_Box;  //碰撞箱

    int Motion_Rate;        //帧率
    int Motion_RateCount;   //计数器

    int HP;
    int EP;

    SDL_Rect HP_Pos;
    SDL_Rect EP_Pos;

} Dino;

extern Dino Player;

void Dino_Init();

void Dino_Quit();

bool Dino_SpeedUp();

int Dino_Get_Y();

int Dino_Get_EP();

SDL_Rect Dino_Get_Collision();

bool Dino_Failed();

void Dino_Use_EP();

void Dino_Hit(bool is_energy);

void Dino_Jump();

void Dino_Sprint();

void Dino_DeSprint();

void Dino_GodMode(bool is_press);

void Dino_Update();

SDL_Texture* Dino_Get_Current_Texture();

void Dino_Draw(SDL_Renderer *renderer);

void UI_Draw(SDL_Renderer *renderer);

#endif // DINO_H
