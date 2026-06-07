#include "Resource.h"

// 字体
#define FONT_TTF "../resource/TEXTS.ttf"
TTF_Font *Font_Score;
TTF_Font *Font_GameState;
SDL_Color Font_Color;
SDL_Rect Score_Rect;
SDL_Rect HighScore_Rect;
SDL_Rect GameState_Rect_1;
SDL_Rect GameState_Rect_2;

char *Score_str, *HighScore_str;
int HIGH_SCORE = 0;

// 背景
#define LAYER_GROUND_PNG "../resource/Textures/LAYER_GROUND.png"
#define LAYER_CLOUD_PNG "../resource/Textures/LAYER_CLOUD.png"
#define LAYER_MOON_PNG "../resource/Textures/LAYER_MOON.png"
#define LAYER_STAR_PNG "../resource/Textures/LAYER_STAR.png"
SDL_Texture *LAYER_GROUND_TEXTURE;
SDL_Texture *LAYER_CLOUD_TEXTURE;
SDL_Texture *LAYER_MOON_TEXTURE;
SDL_Texture *LAYER_STAR_TEXTURE;

// 恐龙
#define Run1_PNG "../resource/Textures/Run1.png"
#define Run2_PNG "../resource/Textures/Run2.png"
#define Sprint1_PNG "../resource/Textures/Sprint1.png"
#define Sprint2_PNG "../resource/Textures/Sprint2.png"
#define Idle_PNG "../resource/Textures/Idle.png"
#define Fail_PNG "../resource/Textures/Fail.png"
SDL_Texture *Dino_Run1_Texture;
SDL_Texture *Dino_Run2_Texture;
SDL_Texture *Dino_Sprint1_Texture;
SDL_Texture *Dino_Sprint2_Texture;
SDL_Texture *Dino_Idle_Texture;
SDL_Texture *Dino_Fail_Texture;

// 障碍物
#define Cactus_BIG_1_PNG "../resource/Textures/Cactus_BIG1.png"
#define Cactus_BIG_2_PNG "../resource/Textures/Cactus_BIG2.png"
#define Cactus_MIX_PNG "../resource/Textures/Cactus_MIX.png"
#define Cactus_SMALL_1_PNG "../resource/Textures/Cactus_SMALL1.png"
#define Cactus_SMALL_2_PNG "../resource/Textures/Cactus_SMALL2.png"
#define Cactus_SMALL_3_PNG "../resource/Textures/Cactus_SMALL3.png"
#define Bird1_PNG "../resource/Textures/Bird1.png"
#define Bird2_PNG "../resource/Textures/Bird2.png"
SDL_Texture *Cactus_BIG_1_TEXT;
SDL_Texture *Cactus_BIG_2_TEXT;
SDL_Texture *Cactus_MIX_TEXT;
SDL_Texture *Cactus_SMALL_1_TEXT;
SDL_Texture *Cactus_SMALL_2_TEXT;
SDL_Texture *Cactus_SMALL_3_TEXT;
SDL_Texture *Bird1_TEXT;
SDL_Texture *Bird2_TEXT;

// 道具及效果
#define Energy_PNG "../resource/Textures/Energyball.png"
#define Fireball_PNG "../resource/Textures/Fireball.png"
SDL_Texture *Energy_TEXT;
SDL_Texture *Fireball_TEXT;

// 生命和能量
#define HP1_PNG "../resource/Textures/HP1.png"
#define HP2_PNG "../resource/Textures/HP2.png"
#define HP3_PNG "../resource/Textures/HP3.png"
#define EP0_PNG "../resource/Textures/EP0.png"
#define EP1_PNG "../resource/Textures/EP1.png"
#define EP2_PNG "../resource/Textures/EP2.png"
#define EP3_PNG "../resource/Textures/EP3.png"
SDL_Texture *HP1_TEXT;
SDL_Texture *HP2_TEXT;
SDL_Texture *HP3_TEXT;
SDL_Texture *EP0_TEXT;
SDL_Texture *EP1_TEXT;
SDL_Texture *EP2_TEXT;
SDL_Texture *EP3_TEXT;

// 音频
Uint8 *jump_sound;
Uint32 jump_sound_len;
Uint8 *score_sound;
Uint32 score_sound_len;
#define JUMP_WAV  "../resource/Audios/JUMP.wav"
#define SCORE_WAV "../resource/Audios/SCORE.wav"
SDL_AudioSpec JUMP_Spec;
SDL_AudioSpec SCORE_Spec;

void Resource_Load(SDL_Renderer *renderer)
{
    // 字体
    Font_Score = TTF_OpenFont(FONT_TTF, 32);
    Font_GameState = TTF_OpenFont(FONT_TTF, 32);
    Font_Color = (SDL_Color){255, 255, 255, 255}; // 白色
    
    Score_Rect = (SDL_Rect){1260, 20, 100, 32};
    HighScore_Rect = (SDL_Rect){1400, 20, 130, 32};
    GameState_Rect_1 = (SDL_Rect){500, 300, 400, 32};
    GameState_Rect_2 = (SDL_Rect){500, 350, 400, 32};
    
    Score_str = (char*)malloc(16 * sizeof(char));
    HighScore_str = (char*)malloc(16 * sizeof(char));

    // 背景
    LAYER_GROUND_TEXTURE = IMG_LoadTexture(renderer, LAYER_GROUND_PNG);
    LAYER_CLOUD_TEXTURE = IMG_LoadTexture(renderer, LAYER_CLOUD_PNG);
    LAYER_MOON_TEXTURE = IMG_LoadTexture(renderer, LAYER_MOON_PNG);
    LAYER_STAR_TEXTURE = IMG_LoadTexture(renderer, LAYER_STAR_PNG);

    // 恐龙
    Dino_Run1_Texture = IMG_LoadTexture(renderer, Run1_PNG);
    Dino_Run2_Texture = IMG_LoadTexture(renderer, Run2_PNG);
    Dino_Sprint1_Texture = IMG_LoadTexture(renderer, Sprint1_PNG);
    Dino_Sprint2_Texture = IMG_LoadTexture(renderer, Sprint2_PNG);
    Dino_Idle_Texture = IMG_LoadTexture(renderer, Idle_PNG);
    Dino_Fail_Texture = IMG_LoadTexture(renderer, Fail_PNG);

    // 障碍物
    Cactus_BIG_1_TEXT = IMG_LoadTexture(renderer, Cactus_BIG_1_PNG);
    Cactus_BIG_2_TEXT = IMG_LoadTexture(renderer, Cactus_BIG_2_PNG);
    Cactus_MIX_TEXT = IMG_LoadTexture(renderer, Cactus_MIX_PNG);
    Cactus_SMALL_1_TEXT = IMG_LoadTexture(renderer, Cactus_SMALL_1_PNG);
    Cactus_SMALL_2_TEXT = IMG_LoadTexture(renderer, Cactus_SMALL_2_PNG);
    Cactus_SMALL_3_TEXT = IMG_LoadTexture(renderer, Cactus_SMALL_3_PNG);
    Bird1_TEXT = IMG_LoadTexture(renderer, Bird1_PNG);
    Bird2_TEXT = IMG_LoadTexture(renderer, Bird2_PNG);

    // 道具及效果
    Energy_TEXT = IMG_LoadTexture(renderer, Energy_PNG);
    Fireball_TEXT = IMG_LoadTexture(renderer, Fireball_PNG);

    // 生命和能量
    HP1_TEXT = IMG_LoadTexture(renderer, HP1_PNG);
    HP2_TEXT = IMG_LoadTexture(renderer, HP2_PNG);
    HP3_TEXT = IMG_LoadTexture(renderer, HP3_PNG);
    EP0_TEXT = IMG_LoadTexture(renderer, EP0_PNG);
    EP1_TEXT = IMG_LoadTexture(renderer, EP1_PNG);
    EP2_TEXT = IMG_LoadTexture(renderer, EP2_PNG);
    EP3_TEXT = IMG_LoadTexture(renderer, EP3_PNG);

    // 音频
    SDL_LoadWAV(JUMP_WAV, &JUMP_Spec, &jump_sound, &jump_sound_len);
    SDL_LoadWAV(SCORE_WAV, &SCORE_Spec, &score_sound, &score_sound_len);
}

void Print_Score(SDL_Renderer *renderer, int score, int high_score)
{
    snprintf(Score_str, 12, "SCORE %d", score);
    snprintf(HighScore_str, 14, "HIGHEST %d", high_score);

    SDL_Surface* surf_score = TTF_RenderUTF8_Blended(Font_Score, Score_str, Font_Color);
    SDL_Surface* surf_highest = TTF_RenderUTF8_Blended(Font_Score, HighScore_str, Font_Color);

    SDL_Texture* tex_score = SDL_CreateTextureFromSurface(renderer, surf_score);
    SDL_Texture* tex_highest = SDL_CreateTextureFromSurface(renderer, surf_highest);

    SDL_RenderCopy(renderer, tex_score, NULL, &Score_Rect);
    SDL_RenderCopy(renderer, tex_highest, NULL, &HighScore_Rect);

    SDL_FreeSurface(surf_score);
    SDL_FreeSurface(surf_highest);
    SDL_DestroyTexture(tex_score);
    SDL_DestroyTexture(tex_highest);
}

void Print_Game(SDL_Renderer *renderer, int index)
{
    const char *text1 = NULL, *text2 = NULL;
    SDL_Rect *rect1 = NULL, *rect2 = NULL;

    switch (index)
    {
        case -1: // 开始
            text1 = "Welcome to Dino Run!";
            text2 = "Press Space to Start Running!";
            rect1 = &GameState_Rect_1;
            rect2 = &GameState_Rect_2;
            break;

        case -2: // 结束
            text1 = "Oh You are Out of HP";
            text2 = "Press R to Restart!";
            rect1 = &GameState_Rect_1;
            rect2 = &GameState_Rect_2;
            break;

        case -3: // 暂停
            text1 = "Game Paused";
            text2 = "Press ESC to Continue!";
            rect1 = &GameState_Rect_1;
            rect2 = &GameState_Rect_2;
            break;

        default:
            return;
    }

    SDL_Surface *surf1 = NULL, *surf2 = NULL;
    SDL_Texture *texture1 = NULL, *texture2 = NULL;

    // 第一行文字
    surf1 = TTF_RenderUTF8_Blended(Font_GameState, text1, Font_Color);
    if (surf1) {
        texture1 = SDL_CreateTextureFromSurface(renderer, surf1);
        SDL_RenderCopy(renderer, texture1, NULL, rect1);
    }

    // 第二行文字
    surf2 = TTF_RenderUTF8_Blended(Font_GameState, text2, Font_Color);
    if (surf2) {
        texture2 = SDL_CreateTextureFromSurface(renderer, surf2);
        SDL_RenderCopy(renderer, texture2, NULL, rect2);
    }
    
    SDL_FreeSurface(surf1);
    SDL_FreeSurface(surf2);
    SDL_DestroyTexture(texture1);
    SDL_DestroyTexture(texture2);
}

SDL_Texture* UI_Texture(int index)
{
    switch (index)
    {
        case 1: return HP1_TEXT;
        case 2: return HP2_TEXT;
        case 3: return HP3_TEXT;
        case 4: return EP0_TEXT;
        case 5: return EP1_TEXT;
        case 6: return EP2_TEXT;
        case 7: return EP3_TEXT; 
        default: return NULL;
    }
}

SDL_Texture* Background_Texture(int index)
{
    switch (index)
    {
        case 1: return LAYER_GROUND_TEXTURE;
        case 2: return LAYER_CLOUD_TEXTURE;
        case 3: return LAYER_MOON_TEXTURE;
        case 4: return LAYER_STAR_TEXTURE;
        default: return NULL;
    }
}

SDL_Texture* Obstacle_Texture(int index)
{
    switch (index)
    {
        case 1: return Cactus_BIG_1_TEXT;
        case 2: return Cactus_BIG_2_TEXT;
        case 3: return Cactus_MIX_TEXT;
        case 4: return Cactus_SMALL_1_TEXT;
        case 5: return Cactus_SMALL_2_TEXT;
        case 6: return Cactus_SMALL_3_TEXT;
        case 7: return Bird1_TEXT;
        case 8: return Bird2_TEXT;
        case 9: return Energy_TEXT;
        case 10: return Fireball_TEXT;
        default: return NULL;
    }
}

SDL_Texture* Dino_Texture(int index)
{
    switch (index)
    {
        case 1: return Dino_Run1_Texture;
        case 2: return Dino_Run2_Texture;
        case 3: return Dino_Sprint1_Texture;
        case 4: return Dino_Sprint2_Texture;
        case 5: return Dino_Idle_Texture;
        case 6: return Dino_Fail_Texture;
        default: return NULL;
    }
}

void Resource_Destroy()
{
    // 背景
    SDL_DestroyTexture(LAYER_GROUND_TEXTURE);
    SDL_DestroyTexture(LAYER_CLOUD_TEXTURE);
    SDL_DestroyTexture(LAYER_MOON_TEXTURE);
    SDL_DestroyTexture(LAYER_STAR_TEXTURE);

    // 恐龙
    SDL_DestroyTexture(Dino_Run1_Texture);
    SDL_DestroyTexture(Dino_Run2_Texture);
    SDL_DestroyTexture(Dino_Sprint1_Texture);
    SDL_DestroyTexture(Dino_Sprint2_Texture);
    SDL_DestroyTexture(Dino_Idle_Texture);
    SDL_DestroyTexture(Dino_Fail_Texture);

    // 障碍物
    SDL_DestroyTexture(Cactus_BIG_1_TEXT);
    SDL_DestroyTexture(Cactus_BIG_2_TEXT);
    SDL_DestroyTexture(Cactus_MIX_TEXT);
    SDL_DestroyTexture(Cactus_SMALL_1_TEXT);
    SDL_DestroyTexture(Cactus_SMALL_2_TEXT);
    SDL_DestroyTexture(Cactus_SMALL_3_TEXT);
    SDL_DestroyTexture(Bird1_TEXT);
    SDL_DestroyTexture(Bird2_TEXT);

    // 道具
    SDL_DestroyTexture(Energy_TEXT);
    SDL_DestroyTexture(Fireball_TEXT);

    // UI
    SDL_DestroyTexture(HP1_TEXT);
    SDL_DestroyTexture(HP2_TEXT);
    SDL_DestroyTexture(HP3_TEXT);
    SDL_DestroyTexture(EP0_TEXT);
    SDL_DestroyTexture(EP1_TEXT);
    SDL_DestroyTexture(EP2_TEXT);
    SDL_DestroyTexture(EP3_TEXT);

    // 音频
    SDL_FreeWAV(jump_sound);
    SDL_FreeWAV(score_sound);

    // 字体
    TTF_CloseFont(Font_Score);
    TTF_CloseFont(Font_GameState);

    // 字符串
    free(Score_str);
    free(HighScore_str);
}

// 保存加载分数，if判断(在main)
void SaveHighScore(int score)
{
    FILE* fp = fopen("../resource/highscore.txt", "w");
    if (fp != NULL)
    {
        fprintf(fp, "%d", score);
        fclose(fp);
    }
}

int LoadHighScore(void)
{
    int score = 0;
    FILE* fp = fopen("../resource/highscore.txt", "r");
    if (fp != NULL)
    {
        fscanf(fp, "%d", &score);
        fclose(fp);
    }
    return score;
}