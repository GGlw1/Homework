#include "Resource.h"

//字体
#define FONT_TTF "../resource/TEXTS.ttf"
TTF_Font *Font_Score;
TTF_Font *Font_GameState;
SDL_Texture *Score_Textures;
SDL_Texture *HighScore_Textures;
SDL_Texture *GameState_Textures;
SDL_Color Font_Color;
SDL_Rect Score_Rect;
SDL_Rect HighScore_Rect;
SDL_Rect GameState_Rect_1;
SDL_Rect GameState_Rect_2;
char *Score_str,*HighScore_str;//TTF_RenderUTF8_Blended需要int转char*
int HIGH_SCORE = 0;

//保存加载分数，if判断是否需要更新(main.cpp)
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
