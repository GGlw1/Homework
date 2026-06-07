#include "Fireball.h"

Fireball* Fireball_Create(int y)
{
    Fireball* p = (Fireball*)malloc(sizeof(Fireball));
    if (!p) {
        printf("Fireball_Memory_Create Failed!\n");
        return NULL;
    }
    
    p->pos.x = FIREBALL_SPAWN_X;
    p->pos.y = y + 20;
    p->pos.w = FIREBALL_WIDTH;
    p->pos.h = FIREBALL_HEIGHT;
    
    return p;
}

bool Fireball_Update(Fireball* self)
{
    if (!self) {
        return true;
    }
    
    self->pos.x += FIREBALL_SPEED;
    
    if (self->pos.x > FIREBALL_DESTROY_X) {
        return true;
    }
    
    return false;
}

bool Fireball_Hit(Fireball* self, SDL_Rect* rect)
{
    if (!self || !rect) {
        return false;
    }
    
    return (self->pos.x < (rect->x + rect->w) &&
            (self->pos.x + self->pos.w) > rect->x &&
            self->pos.y < (rect->y + rect->h) &&
            (self->pos.y + self->pos.h) > rect->y);
}

void Fireball_Draw(SDL_Renderer* renderer, Fireball* self)
{
    if (!self || !renderer) {
        return;
    }
    SDL_RenderCopy(renderer, Obstacle_Texture(10), NULL, &self->pos);
}

void Fireball_Destroy(Fireball* self)
{
    if (self) {
        free(self);
    }
}