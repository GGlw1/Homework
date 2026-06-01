#include "Common.h"

//窗口大小
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 900
//火球速度
#define FIREBALL_SPEED 60

#undef main

SDL_Window *Window;
SDL_Surface *Surface;
SDL_Renderer *Renderer;

//游戏状态
int Setspeed;
int SetspeedSaver;  //保存速度（暂停）
bool IsGameOver;
bool IsGameWelcome = true;
bool IsGamePause;

bool SPACE_PRESSED;
bool DOWN_PRESSED;
bool RESTART_PRESSED;
bool ATTACK;

//数据
int score;
int current_high_score;

int Obstacle;

void Event_Loop();
void Game_Init();
void Background_Init();
void Keyboard_Control();
void PauseGame();
void GameOver();
void DestroyGame();
void QuitGame();

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0)
    {
        printf("SDL_Init_Error: %s\n", SDL_GetError());
        return -1;
    }

    Window = SDL_CreateWindow("Runz's Dino", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    Renderer = SDL_CreateRenderer(Window, -1, SDL_RENDERER_ACCELERATED);
    
    TTF_Init();

    while (1)
    {
        Game_Init();
        
        SDL_SetRenderDrawColor(Renderer, 32, 33, 36, 255);//灰色背景
        SDL_RenderClear(Renderer);
        
        Resource_Load(Renderer);

        Background_Init();
        Dino_Init();

        Event_Loop();

        DestroyGame();
    }
    QuitGame();
    return 0;
}