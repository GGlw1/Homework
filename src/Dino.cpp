#include "Dino.h"

Dino Player;

static bool global_audio_initialized = false;
static Mix_Chunk* JUMP_SOUND = NULL;
static Mix_Chunk* SCORE_SOUND = NULL;
static Mix_Chunk* HURT_SOUND = NULL;
static Mix_Chunk* GOD_SOUND = NULL;
static Mix_Chunk* SHOOT_SOUND = NULL;

static void Play(Mix_Chunk* sound) {
    
    if (!global_audio_initialized) return;
        Mix_PlayChannel(-1, sound, 0);

}

void Dino_Init() {

    if (!global_audio_initialized) {
        if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
            printf("Audios_Init Failed: %s\n", Mix_GetError());
        } else {
            Mix_AllocateChannels(8);
            Mix_Volume(-1, MIX_MAX_VOLUME);

            JUMP_SOUND = Mix_LoadWAV("../resource/Audios/JUMP.wav");
            SCORE_SOUND = Mix_LoadWAV("../resource/Audios/SCORE.wav");
            HURT_SOUND = Mix_LoadWAV("../resource/Audios/HURT.wav");
            GOD_SOUND = Mix_LoadWAV("../resource/Audios/GOD.wav");
            SHOOT_SOUND = Mix_LoadWAV("../resource/Audios/SHOOT.wav");
            global_audio_initialized = true;
        }
    }

    Player.HP=3;
    Player.EP=3;
    Player.God_Mode_Timer=0;
    Player.Hurt_Flash_Timer=0;
    Player.Motion_Rate=5;
    Player.Motion_RateCount=1;

    Player.Failed=false;
    Player.IsInAir=false;
    Player.IsSprint=false;
    Player.After_Hit=false;
    Player.God_Mode=false;
    Player.Velocity=0;

    Player.Pos.x=20;
    Player.Pos.y=GROUND_HEIGHT;
    Player.Pos.w=200;
    Player.Pos.h=200;

    //碰撞箱
    Player.Collision_Box.x=Player.Pos.x+40;
    Player.Collision_Box.y=Player.Pos.y+40;
    Player.Collision_Box.w=100;
    Player.Collision_Box.h=150;

    Player.HP_Pos.x=20;
    Player.HP_Pos.y=700;
    Player.HP_Pos.w=200;
    Player.HP_Pos.h=60;

    Player.EP_Pos.x = 270;
    Player.EP_Pos.y = 700;
    Player.EP_Pos.w = 200;
    Player.EP_Pos.h = 60;
}

void Dino_Quit()
{
    if (global_audio_initialized) {
        Mix_HaltChannel(-1);
        if (JUMP_SOUND) Mix_FreeChunk(JUMP_SOUND);
        if (SCORE_SOUND) Mix_FreeChunk(SCORE_SOUND);
        if (HURT_SOUND) Mix_FreeChunk(HURT_SOUND);
        if (GOD_SOUND) Mix_FreeChunk(GOD_SOUND);
        if (SHOOT_SOUND) Mix_FreeChunk(SHOOT_SOUND);
        Mix_CloseAudio();
        global_audio_initialized = false;
    }
}

bool Dino_SpeedUp()
{
    return Player.IsSprint;
}   //俯身冲刺加速

int Dino_Get_Y()
{
    if (!Player.IsSprint) {
        return Player.Collision_Box.y + 30;
    } else {
        return Player.Collision_Box.y + 20;
    }
}   //获取Y坐标

int Dino_Get_EP()
{
    return Player.EP;
}

SDL_Rect Dino_Get_Collision()
{
    return Player.Collision_Box;
}

bool Dino_Failed()
{
    if (Player.HP > 0) {
        return false;
    } else {
        return true;
    }
}

void Dino_Use_EP()
{
    if (Player.EP > 0) {
        Player.EP--;
        Play(SHOOT_SOUND);
    }
}

void Dino_Hit(bool is_energy)
{
    //吃到能量球
    if (is_energy) {
        if (Player.EP < 3) {
            Player.EP++;
            Play(SCORE_SOUND);
        }
    } 
    //其他
    else {
        if (Player.God_Mode || Player.After_Hit) {
            return;
        }
        if (Player.HP > 0) {
            Player.HP--;
        }
        Player.After_Hit = true;
        Player.Hurt_Flash_Timer = HURT_FLASH_DURATION;
        Play(HURT_SOUND);

        if (Player.HP <= 0) {
            Player.Failed = true;
            Mix_HaltChannel(-1);
        }
    }
}

void Dino_Jump()
{
    if (!Player.IsInAir && !Player.IsSprint) {
        Player.Velocity = JUMP_VELOCITY;
        Player.IsInAir = true;
        Play(JUMP_SOUND);
    }
}

void Dino_GodMode(bool is_press)
{
    if (is_press && !Player.God_Mode && !Player.After_Hit && Player.EP >= 3) {
        Player.God_Mode = true;
        Player.God_Mode_Timer = GOD_MODE_DURATION;
        Player.EP = 0;
        Play(GOD_SOUND); 
    }
}

void Dino_Sprint()
{
    if (!Player.IsInAir) {
        Player.IsSprint = true;
        Player.Collision_Box.x = Player.Pos.x;
        Player.Collision_Box.y = Player.Pos.y + 100;
        Player.Collision_Box.w = 200;
        Player.Collision_Box.h = 100;
        Player.Motion_Rate = 4;
    } else {
        Player.Velocity = FALL_VELOCITY;
    }
}

void Dino_DeSprint()
{
    if (!Player.IsSprint) {
        return;
    }

    Player.IsSprint = false;
    Player.Motion_Rate = 5;
    Player.Motion_RateCount = 1;

    Player.Collision_Box.x = Player.Pos.x + 40;
    Player.Collision_Box.w = 100;
    Player.Collision_Box.h = 150;

    if (!Player.IsInAir) {
        Player.Collision_Box.y = GROUND_HEIGHT + 40;
    } else {
        Player.Collision_Box.y = Player.Pos.y + 40;
    }
}

void Dino_Update()
{
    if (Player.God_Mode) {
        Player.God_Mode_Timer--;
        if (Player.God_Mode_Timer <= 0) {
            Player.God_Mode = false;
        }
    }

    if (Player.After_Hit) {
        Player.Hurt_Flash_Timer--;
        if (Player.Hurt_Flash_Timer <= 0) {
            Player.After_Hit = false;
        }
    }

    if (!Player.Velocity && !Player.IsInAir) {
        return;
    }

    int delta_y = Player.Velocity / 60;

    if (Player.Pos.y - delta_y > GROUND_HEIGHT) {
        Player.Pos.y = GROUND_HEIGHT;
        Player.Collision_Box.y = GROUND_HEIGHT + 40;
        Player.IsInAir = false;
        Player.Velocity = 0;
        return;
    }

    Player.Pos.y -= delta_y;
    Player.Collision_Box.y = Player.Pos.y + (Player.IsSprint ? 100 : 40);
    Player.Velocity -= GRAVITY;

}

SDL_Texture* Dino_Get_Current_Texture()
{
    int rate = Player.Motion_RateCount / Player.Motion_Rate;

    if (Player.Failed) {
        return Dino_Texture(6);
    }
    if (Player.IsInAir) {
        return Dino_Texture(5);
    }
    if (Player.IsSprint) {
        return (rate == 0) ? Dino_Texture(3) : Dino_Texture(4);
    }

    return (rate == 0) ? Dino_Texture(1) : Dino_Texture(2);

}

void Dino_Draw(SDL_Renderer *renderer)
{
    Player.Motion_RateCount++;
    if (Player.Motion_RateCount >= 2 * Player.Motion_Rate) {
        Player.Motion_RateCount = 1;
    }

    SDL_Texture *tex = Dino_Get_Current_Texture();
    if (!tex || !renderer) {
        return;
    }

    Uint8 alpha = 255;
    if (Player.God_Mode) {
        //无敌 慢+亮
        //半周期闪烁
        alpha = (Player.God_Mode_Timer % GOD_MODE_FLASH_RATE < GOD_MODE_FLASH_RATE / 2) ? 255 : 80;
    } else if (Player.After_Hit) {
        //受伤 快+暗
        alpha = (Player.Hurt_Flash_Timer % HURT_FLASH_RATE < HURT_FLASH_RATE / 2) ? 255 : 60;
    }

    SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    SDL_SetTextureAlphaMod(tex, alpha);
    SDL_RenderCopy(renderer, tex, NULL, &Player.Pos);

    // SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    // SDL_RenderDrawRect(renderer, &Player.Collision_Box);
    
}

void UI_Draw(SDL_Renderer *renderer)
{
    if (!renderer) {
        return;
    }

    SDL_Texture *hp_tex = UI_Texture(Player.HP);
    if (hp_tex) {
        SDL_RenderCopy(renderer, hp_tex, NULL, &Player.HP_Pos);
    }

    SDL_Texture *ep_tex = UI_Texture(Player.EP + 4);
    if (ep_tex) {
        SDL_RenderCopy(renderer, ep_tex, NULL, &Player.EP_Pos);
    }
}