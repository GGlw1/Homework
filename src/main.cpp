#include "Resource.h"
#include "Background.h"
#include "Dino.h"
#include "Fireball.h"
#include "Obstacle.h"
#include <time.h>

#define WINDOW_WIDTH    1600
#define WINDOW_HEIGHT   900
#define FRAMERATE       60//60帧

#undef main

SDL_Window *Window = NULL;
SDL_Renderer *Renderer = NULL;

Background *LAYER_GROUND;
Background *LAYER_CLOUD;
Background *LAYER_MOON;
Background *LAYER_STAR;

//游戏相关
int Setspeed;
int Setspeedsaver;//暂停保存速度
bool IsGameOver;
bool IsGameWelcome;
bool IsGamePause;
bool SPACE_PRESSED;
bool DOWN_PRESSED;
bool RESTART_PRESSED;
bool ATTACK;
int score;
int current_high_score;
int obstacle_timer;
//最多存在5个障碍物和三个火球
Obstacle *obstacle_list[5];
Fireball *fire_list[3];

void Event_Loop();
void Game_Init();
void DestroyGame();
void QuitGame();
void Spawn_Obstacle();
void Check_Fire_Collision();
void Framerate_Control(int begin_tick);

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
    RESTART_PRESSED = false;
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

void Event_Loop()
{
    while (1)
    {
        int begin_tick = SDL_GetTicks();
        SDL_Event event;

        SDL_SetRenderDrawColor(Renderer, 32, 33, 36, 255);
        SDL_RenderClear(Renderer);

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                DestroyGame();
                QuitGame();
            }

            if (event.type == SDL_KEYDOWN)
            {
                SDL_KeyCode key = event.key.keysym.sym;
                if (key == SDLK_w || key == SDLK_SPACE || key == SDLK_UP)
                {
                    SPACE_PRESSED = true;
                }
                if (key == SDLK_s || key == SDLK_DOWN)
                {
                    DOWN_PRESSED = true;
                }
                if (key == SDLK_a || key == SDLK_LEFT)
                {
                    Dino_GodMode(true);
                }
                if (key == SDLK_d || key == SDLK_RIGHT)
                {
                    ATTACK = true;
                }
                if (key == SDLK_r)
                {
                    RESTART_PRESSED = true;
                }
                if (key == SDLK_ESCAPE && !IsGameWelcome && !IsGameOver)
                {
                    IsGamePause = !IsGamePause;
                }
            }
            if (event.type == SDL_KEYUP)
            {
                SDL_KeyCode key = event.key.keysym.sym;

                if (key == SDLK_w || key == SDLK_SPACE || key == SDLK_UP)
                {
                    SPACE_PRESSED = false;
                }
                if (key == SDLK_s || key == SDLK_DOWN)
                {
                    DOWN_PRESSED = false;
                    Dino_DeSprint();
                }
            }
        if (IsGamePause)
        {
            Setspeedsaver = Setspeed;
            Setspeed = 0;
            Print_Game(Renderer, -3);
        }
        else
        {
            Setspeed = Setspeedsaver;
        }

        Background_Update(LAYER_STAR, Setspeed);
        Background_Update(LAYER_MOON, Setspeed);
        Background_Update(LAYER_CLOUD, Setspeed);
        Background_Update(LAYER_GROUND, Setspeed);

        if (!IsGamePause)
        {
            Dino_Update();
            if (IsGameWelcome)
            {
                Print_Game(Renderer, -1);
                Setspeed = 0;
                if (SPACE_PRESSED)
                {
                    IsGameWelcome = false;
                    Setspeed = 2;
                }
            }

            if (!IsGameWelcome && !IsGameOver)
            {
                if (DOWN_PRESSED)
                {
                    Dino_Sprint();
                }
                if (SPACE_PRESSED)
                {
                    Dino_Jump();
                }
                score += Setspeed;
                if (score > current_high_score)
                {
                    current_high_score = score;
                    SaveHighScore(current_high_score);
                }
                //场景加速
                if (score > 3000)
                    Setspeed = 3;
                if (score > 6000)
                    Setspeed = 4;

                obstacle_timer++;
                if (obstacle_timer > 120 / Setspeed)
                {
                    Spawn_Obstacle();
                    obstacle_timer = 0;
                }
                //火球发射
                if (ATTACK)
                {
                    for (int i = 0; i < 3; i++)
                    {
                        if (fire_list[i] == NULL)
                        {
                            fire_list[i] = Fireball_Create(Dino_Get_Y());
                            if (fire_list[i] != NULL)
                            {
                                Dino_Use_EP();
                            }
                            break;
                        }
                    }
                    ATTACK = false;
                }

                //火球更新和碰撞检测
                for (int i = 0; i < 3; i++)
                {
                    if (fire_list[i] != NULL)
                    {
                        if (Fireball_Update(fire_list[i]))
                        {
                            Fireball_Destroy(fire_list[i]);
                            fire_list[i] = NULL;
                        }
                    }
                }
                Check_Fire_Collision();

                //障碍物更新+碰撞
                for (int i = 0; i < 5; i++)
                {
                    if (obstacle_list[i] != NULL)
                    {
                        Obstacle_Update(obstacle_list[i]);
                        Obstacle_Check_HitDino(obstacle_list[i]);
                        if (obstacle_list[i]->pos.x < -200)
                        {
                            Obstacle_Destroy(obstacle_list[i]);
                            obstacle_list[i] = NULL;
                        }
                    }
                }

                if (Dino_Failed())
                {
                    IsGameOver = true;
                    Setspeed = 0;
                }
            }

            if (IsGameOver)
            {
                Print_Game(Renderer, -2);
                if (RESTART_PRESSED)
                {
                    break;
                }
            }
        }

//////////////////////////////////////////////////////        
//////////////////----绘制----////////////////////////
//////////////////////////////////////////////////////

        if (LAYER_STAR)    Background_Draw(Renderer, LAYER_STAR);
        if (LAYER_MOON)    Background_Draw(Renderer, LAYER_MOON);
        if (LAYER_CLOUD)   Background_Draw(Renderer, LAYER_CLOUD);
        if (LAYER_GROUND)  Background_Draw(Renderer, LAYER_GROUND);

        for (int i = 0; i < 5; i++)
        {
            if (obstacle_list[i] != NULL)
            {
                Obstacle_Draw(Renderer, obstacle_list[i], Setspeed);
            }
        }
        //绘制火球
        for (int i = 0; i < 3; i++)
        {
            if (fire_list[i] != NULL)
            {
                Fireball_Draw(Renderer, fire_list[i]);
            }
        }

        //绘制恐龙+UI+分数
        Dino_Draw(Renderer);
        UI_Draw(Renderer);
        Print_Score(Renderer, score / 10, current_high_score / 10);//计算分数和显示分数不一致

        //刷新
        SDL_RenderPresent(Renderer);

        Framerate_Control(begin_tick);
    }
}

void Spawn_Obstacle(){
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

//60fps
void Framerate_Control(int begin_tick) {
    int frame_time = SDL_GetTicks() - begin_tick;
    if (frame_time < 1000 / FRAMERATE) {
        SDL_Delay(1000 / FRAMERATE - frame_time);
    }
}

//销毁资源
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
//退出
void QuitGame() {
    SDL_DestroyRenderer(Renderer);
    SDL_DestroyWindow(Window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    exit(0);
}