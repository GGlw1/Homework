#ifndef RESOURCE_H
#define RESOURCE_H

#include "Common.h"
#include <string.h>

SDL_Texture* UI_Texture(int index);
SDL_Texture* Dino_Texture(int index);
SDL_Texture* Obstacle_Texture(int index);
SDL_Texture* Background_Texture(int index);

extern int HIGH_SCORE;
extern char *Score_str, *HighScore_str;
extern Uint8* jump_sound;
extern Uint32 jump_sound_len;
extern SDL_AudioSpec JUMP_Spec;
extern Uint8* score_sound;
extern Uint32 score_sound_len;
extern SDL_AudioSpec SCORE_Spec;

void Resource_Load(SDL_Renderer *renderer);
void Print_Score(SDL_Renderer *renderer, int score, int high_score);
void Print_Game(SDL_Renderer *renderer, int index);
void Resource_Destroy();
void SaveHighScore(int score);
int LoadHighScore();

#endif // RESOURCE_H