#include "Resource.h"
#include "Background.h"
#include "Dino.h"
#include "Fireball.h"
#include "Obstacle.h"
#include <time.h>
#include <stdio.h>

#define WINDOW_WIDTH    1600
#define WINDOW_HEIGHT   900
#define FRAMERATE       60

#undef main

SDL_Window *Window = NULL;
SDL_Renderer *Renderer = NULL;

Background *LAYER_GROUND;
Background *LAYER_CLOUD;
Background *LAYER_MOON;
Background *LAYER_STAR;

//游戏相关
float Setspeed;
float Setspeedsaver;
bool IsGameOver;
bool IsGameWelcome;
bool IsGamePause;
bool SPACE_PRESSED;
bool DOWN_PRESSED;
bool NEED_RESTART;//重开
bool ATTACK;
int score;
int current_high_score;
int obstacle_timer;
Obstacle *obstacle_list[5];
Fireball *fire_list[3];

void Event_Loop();
void Game_Init();
void Background_Init();
void DestroyGame();
void QuitGame();
void Spawn_Obstacle();
void Check_Fire_Collision();
void Key_Interact();

int main()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        printf("SDL_Init Failed:%s\n", SDL_GetError());
        return -1;
    }

    Window = SDL_CreateWindow("Dino_Run", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (Window == NULL) {
        printf("Window_Create Failed:%s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    Renderer = SDL_CreateRenderer(Window, -1, SDL_RENDERER_ACCELERATED);
    if (Renderer == NULL) {
        printf("Renderer_Create Failed:%s\n", SDL_GetError());
        SDL_DestroyWindow(Window);
        SDL_Quit();
        return -1;
    }

    if (TTF_Init() == -1) {
        printf("TTF_Init Failed:%s\n", TTF_GetError());
        SDL_DestroyRenderer(Renderer);
        SDL_DestroyWindow(Window);
        SDL_Quit();
        return -1;
    }

    current_high_score = LoadHighScore();

    while (1) {
        Game_Init();
        Resource_Load(Renderer);
        Background_Init();
        Dino_Init();
        Event_Loop();
        DestroyGame();
    }
    QuitGame();
    return 0;
}

void Game_Init() {
    srand((unsigned int)time(NULL));
    Setspeed = 2;
    Setspeedsaver = 2;
    score = 0;
    obstacle_timer = 0;

    IsGameOver = false;
    IsGameWelcome = true;
    IsGamePause = false;

    SPACE_PRESSED = false;
    DOWN_PRESSED = false;
    NEED_RESTART = false;
    ATTACK = false;

    memset(obstacle_list, 0, sizeof(obstacle_list));
    memset(fire_list, 0, sizeof(fire_list));
}

void Background_Init() {
    LAYER_GROUND = Background_Create(1, 8);
    LAYER_CLOUD = Background_Create(2, 4);
    LAYER_MOON = Background_Create(3, 1);
    LAYER_STAR = Background_Create(4, 2);
}

void Key_Interact() {
    if (IsGameOver) return;
    if (DOWN_PRESSED) Dino_Sprint();
    if (SPACE_PRESSED) Dino_Jump();
}

void Event_Loop()
{
    while (1)
    {
        int Begin_Tick = SDL_GetTicks();
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT) { DestroyGame(); QuitGame(); }
            if (event.type == SDL_KEYDOWN) {
                SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_w || key == SDLK_SPACE || key == SDLK_UP) {
                    SPACE_PRESSED = true;
                    if (IsGameWelcome) {
                        IsGameWelcome = false;
                        Setspeed = 2;
                    }
                }
                if (key == SDLK_s || key == SDLK_DOWN) DOWN_PRESSED = true;
                if (key == SDLK_a || key == SDLK_LEFT) Dino_GodMode(true);
                if (key == SDLK_d || key == SDLK_RIGHT) ATTACK = true;
                if (key == SDLK_r && IsGameOver) NEED_RESTART = true;
                if (key == SDLK_ESCAPE && !IsGameWelcome && !IsGameOver) {
                    IsGamePause = !IsGamePause;
                }
            }
            if (event.type == SDL_KEYUP) {
                SDL_Keycode key = event.key.keysym.sym;
                if (key == SDLK_w || key == SDLK_SPACE || key == SDLK_UP) SPACE_PRESSED = false;
                if (key == SDLK_s || key == SDLK_DOWN) { DOWN_PRESSED = false; Dino_DeSprint(); }
                if (key == SDLK_a || key == SDLK_LEFT) Dino_GodMode(false);
            }
        }

        if (NEED_RESTART) break;

        SDL_SetRenderDrawColor(Renderer, 32, 33, 36, 255);
        SDL_RenderClear(Renderer);

        if(IsGamePause){
            Background_Update(LAYER_STAR, 0);
            Background_Update(LAYER_MOON, 0);
            Background_Update(LAYER_CLOUD, 0);
            Background_Update(LAYER_GROUND, 0);
        }else{
            Background_Update(LAYER_STAR, Setspeed);
            Background_Update(LAYER_MOON, Setspeed);
            Background_Update(LAYER_CLOUD, Setspeed);
            Background_Update(LAYER_GROUND, Setspeed);
        }

        if (IsGameWelcome) {
            Setspeed = 0;
        }

        Key_Interact();

        if (!IsGamePause)
        {
            Dino_Update();

            if (!IsGameWelcome && !IsGameOver) {
                score += Setspeed;
                if (score > current_high_score) {
                    current_high_score = score;
                    SaveHighScore(current_high_score);
                }
            if (score > 5000)  Setspeed = 2.5f;
            if (score > 10000) Setspeed = 2.8f;
            if (score > 12000) Setspeed = 3.0f;
            if (score > 18000) Setspeed = 3.3f;
            if (score > 25000) Setspeed = 3.7f;
            if (score > 30000) Setspeed = 4.0f;

                obstacle_timer++;
                if (obstacle_timer > 120.0 / Setspeed) {
                    Spawn_Obstacle();
                    obstacle_timer = 0;
                }
                
                //火球发射
                if (ATTACK) {
                    if(Dino_Get_EP()>0){
                        for (int i = 0; i < 3; i++) {
                            if (fire_list[i] == NULL) {
                                fire_list[i] = Fireball_Create(Dino_Get_Y());
                                if (fire_list[i] != NULL) Dino_Use_EP();
                                break;
                        }
                    }
                    }
                    ATTACK = false;
                }

                //火球更新+碰撞
                for (int i = 0; i < 3; i++) {
                    if (fire_list[i] != NULL) {
                        if (Fireball_Update(fire_list[i])) {
                            Fireball_Destroy(fire_list[i]);
                            fire_list[i] = NULL;
                        }
                    }
                }
                Check_Fire_Collision();

                //障碍物更新+碰撞
                for (int i = 0; i < 5; i++) {
                    if (obstacle_list[i] != NULL) {
                        Obstacle_Update(obstacle_list[i],Setspeed);
                        Obstacle_Check_HitDino(obstacle_list[i]);
                        if (obstacle_list[i]->pos.x < -200) {
                            Obstacle_Destroy(obstacle_list[i]);
                            obstacle_list[i] = NULL;
                        }
                    }
                }

                //结束判定
                if (Dino_Failed()) {
                    IsGameOver = true;
                    Setspeed = 0;
                }
            }
        }
/////////////////////////////////////////////////////////////////////////////////
        Background_Draw(Renderer, LAYER_STAR);
        Background_Draw(Renderer, LAYER_MOON);
        Background_Draw(Renderer, LAYER_CLOUD);
        Background_Draw(Renderer, LAYER_GROUND);

        for (int i = 0; i < 5; i++) {
            if (obstacle_list[i] != NULL)
                Obstacle_Draw(Renderer, obstacle_list[i]);
        }
        for (int i = 0; i < 3; i++) {
            if (fire_list[i] != NULL)
                Fireball_Draw(Renderer, fire_list[i]);
        }

        Dino_Draw(Renderer);
        UI_Draw(Renderer);
        Print_Score(Renderer, score / 10, current_high_score / 10);

        //滤镜
        if (IsGameWelcome || IsGameOver || IsGamePause) {
            SDL_SetRenderDrawBlendMode(Renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(Renderer, 0, 0, 0, 150);
            SDL_Rect full_screen = {0, 0, WINDOW_WIDTH, WINDOW_HEIGHT};
            SDL_RenderFillRect(Renderer, &full_screen);
            SDL_SetRenderDrawBlendMode(Renderer, SDL_BLENDMODE_NONE);
        }
        if (IsGameWelcome) {
            Print_Game(Renderer, -1);
        } else if (IsGameOver) {
            Print_Game(Renderer, -2);
        } else if (IsGamePause) {
            Print_Game(Renderer, -3);
        }
        SDL_RenderPresent(Renderer);

        //锁帧
        int End_Tick = SDL_GetTicks();
        int Delay_time = 1000 / FRAMERATE - (End_Tick - Begin_Tick);
        if (Delay_time < 0) Delay_time = 0;
        SDL_Delay(Delay_time);
    }
}

void Spawn_Obstacle(){
    //障碍物至少隔500像素
    int last_obstacle_x = -1000; 
    for (int i = 4; i >= 0; i--) {
        if (obstacle_list[i] != NULL) {
            last_obstacle_x = obstacle_list[i]->pos.x;
            break;
        }
    }
    if (last_obstacle_x > WINDOW_WIDTH - 500) {
        return;
    }
    int index = rand() % 9 + 1;
    for (int i = 0; i < 5; i++) {
        if (obstacle_list[i] == NULL) {
            obstacle_list[i] = Obstacle_Spawn(Renderer, index, WINDOW_WIDTH, 0, Setspeed);
            break;
        }
    }
}

void Check_Fire_Collision() {
    for (int i = 0; i < 3; i++) {
        if (!fire_list[i]) continue;
        for (int j = 0; j < 5; j++) {
            if (!obstacle_list[j]) continue;
            if (Fireball_Hit(fire_list[i], &obstacle_list[j]->collision_box)) {
                Fireball_Destroy(fire_list[i]);
                Obstacle_Destroy(obstacle_list[j]);
                fire_list[i] = NULL;
                obstacle_list[j] = NULL;
                return;
            }
        }
    }
}

void DestroyGame() {
    for (int i = 0; i < 5; i++) if (obstacle_list[i]) Obstacle_Destroy(obstacle_list[i]);
    for (int i = 0; i < 3; i++) if (fire_list[i]) Fireball_Destroy(fire_list[i]);

    Destroy_Background(LAYER_GROUND);
    Destroy_Background(LAYER_CLOUD);
    Destroy_Background(LAYER_MOON);
    Destroy_Background(LAYER_STAR);

    Dino_Quit();
    Resource_Destroy();
}

void QuitGame() {
    SDL_DestroyRenderer(Renderer);
    SDL_DestroyWindow(Window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    exit(0);
}