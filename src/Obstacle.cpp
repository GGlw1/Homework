#include "Obstacle.h"

#define BIRD_WIDTH          200
#define BIRD_HEIGHT         150
#define CACTUS_BIG_WIDTH    100
#define CACTUS_BIG_HEIGHT   200
#define CACTUS_MIX_WIDTH    300
#define CACTUS_MIX_HEIGHT   200
#define CACTUS_SMALL_WIDTH  60
#define CACTUS_SMALL_HEIGHT 120

static int bird_animated_timer = 0;//鸟动画计时器

Obstacle* Obstacle_Create(SDL_Texture* texture, SDL_Rect pos, SDL_Rect collision_box,int speed_x, int speed_y, int health)
{
    Obstacle* obstacle = (Obstacle*)malloc(sizeof(Obstacle));
    if (!obstacle) {
        return NULL;
    }
    obstacle->texture = texture;
    obstacle->pos = pos;
    obstacle->collision_box = collision_box;
    obstacle->speed_x = speed_x;
    obstacle->speed_y = speed_y;
    obstacle->health = health;
    obstacle->animated = false;
    obstacle->is_energy = false;
    return obstacle;

}

void Obstacle_Check_HitDino(Obstacle* self)
{
    if (!self) return;

    SDL_Rect dino_col = Dino_Get_Collision();

    bool collide = (self->collision_box.x < dino_col.x + dino_col.w) &&
                   (self->collision_box.x + self->collision_box.w > dino_col.x) &&
                   (self->collision_box.y < dino_col.y + dino_col.h) &&
                   (self->collision_box.y + self->collision_box.h > dino_col.y);

    if (collide)
    {
        Dino_Hit(self->is_energy);

        if (self->is_energy)
        {
            self->pos.x = -1000;
        }

    }
}

void Obstacle_Move_Out_Of_Screen(Obstacle* self)
{
    if (self)
    {
        self->pos.y = -1000;
    }
}

void Obstacle_Update(Obstacle* self,float current_speed)
{
    if (!self) return;

    self->speed_x = (int)(current_speed*8.0f);
    self->pos.x -= self->speed_x;
    self->pos.y -= self->speed_y;

    self->collision_box.x -= self->speed_x;
    self->collision_box.y -= self->speed_y;

    if (self->animated)
    {
        bird_animated_timer++;

        if (bird_animated_timer > 30)
        {
            bird_animated_timer = 0;
        }
        if (bird_animated_timer > 15)
        {
            self->texture = Obstacle_Texture(7);
        }
        else
        {
            self->texture = Obstacle_Texture(8);
        }
    }
}

void Obstacle_Draw(SDL_Renderer* renderer, Obstacle* self)
{
    if (!self || !renderer) return;
    SDL_RenderCopy(renderer,self->texture,NULL,&self->pos);
    // SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    // SDL_RenderDrawRect(renderer, &self->collision_box);
}

void Obstacle_Destroy(Obstacle* self)
{
    if (self)
    {
        free(self);
    }
}

Obstacle* Obstacle_Spawn(SDL_Renderer* renderer, int index, int x, int y, int set_speed)
{
    SDL_Rect pos = { x, y, 0, 0 };
    SDL_Rect collision_box = { x, y, 0, 0 };

    switch (index)
    {
        case 1:
        case 2:{
            pos.y = rand() % 250 + 200;//随机高度
            pos.w = BIRD_WIDTH;
            pos.h = BIRD_HEIGHT;

            collision_box.x = pos.x+30;
            collision_box.y = pos.y+70;
            collision_box.w = 120;
            collision_box.h = 60;

            Obstacle* bird = Obstacle_Create(Obstacle_Texture(7), pos, collision_box,
                                             set_speed * 8, 0, 1);
            bird->animated = true;//翅膀动画
            return bird;
        }
        case 3://BIG 1
            pos.y = 500;
            pos.w = CACTUS_BIG_WIDTH;
            pos.h = CACTUS_BIG_HEIGHT;
            collision_box.x = pos.x;
            collision_box.y = pos.y;
            collision_box.w = CACTUS_BIG_WIDTH;
            collision_box.h = CACTUS_BIG_HEIGHT;
            return Obstacle_Create(Obstacle_Texture(1), pos, collision_box, set_speed * 8, 0, 1);
        case 4://BIG 2
            pos.y = 500;
            pos.w = CACTUS_BIG_WIDTH * 2;
            pos.h = CACTUS_BIG_HEIGHT;
            collision_box.x = pos.x;
            collision_box.y = pos.y;
            collision_box.w = CACTUS_BIG_WIDTH * 2;
            collision_box.h = CACTUS_BIG_HEIGHT;
            return Obstacle_Create(Obstacle_Texture(2), pos, collision_box, set_speed * 8, 0, 1);
        case 5://MIX
            pos.y = 500;
            pos.w = CACTUS_MIX_WIDTH;
            pos.h = CACTUS_MIX_HEIGHT;
            collision_box.x = pos.x;
            collision_box.y = pos.y;
            collision_box.w = CACTUS_MIX_WIDTH;
            collision_box.h = CACTUS_MIX_HEIGHT;
            return Obstacle_Create(Obstacle_Texture(3), pos, collision_box, set_speed * 8, 0, 1);
        case 6://SMALL 1
            pos.y = 580;
            pos.w = CACTUS_SMALL_WIDTH;
            pos.h = CACTUS_SMALL_HEIGHT;
            collision_box.x = pos.x;
            collision_box.y = pos.y;
            collision_box.w = CACTUS_SMALL_WIDTH;
            collision_box.h = CACTUS_SMALL_HEIGHT;
            return Obstacle_Create(Obstacle_Texture(4), pos, collision_box, set_speed * 8, 0, 1);
        case 7://SMALL 2
            pos.y = 580;
            pos.w = CACTUS_SMALL_WIDTH * 2;
            pos.h = CACTUS_SMALL_HEIGHT;
            collision_box.x = pos.x;
            collision_box.y = pos.y;
            collision_box.w = CACTUS_SMALL_WIDTH * 2;
            collision_box.h = CACTUS_SMALL_HEIGHT;
            return Obstacle_Create(Obstacle_Texture(5), pos, collision_box, set_speed * 8, 0, 1);
        case 8://SMALL 3
            pos.y = 580;
            pos.w = CACTUS_SMALL_WIDTH * 3;
            pos.h = CACTUS_SMALL_HEIGHT;
            collision_box.x = pos.x;
            collision_box.y = pos.y;
            collision_box.w = CACTUS_SMALL_WIDTH * 3;
            collision_box.h = CACTUS_SMALL_HEIGHT;
            return Obstacle_Create(Obstacle_Texture(6), pos, collision_box, set_speed * 8, 0, 1);
        case 9:{
            //ENERGY
            pos.y = rand() % 300 + 150;
            pos.w = 50;
            pos.h = 50;
            collision_box.x = pos.x + 10;
            collision_box.y = pos.y + 10;
            collision_box.w = 30;
            collision_box.h = 30;
            Obstacle* energy = Obstacle_Create(Obstacle_Texture(9), pos, collision_box,set_speed * 8, 0, 1);
            energy->is_energy = true;
            return energy;
        }
        default:
            return NULL;
    }
}