#include "Background.h"

Background *Background_Create(int index, float SpeedMultiplier)
{

    Background *self = (Background*)malloc(sizeof(Background));
    if (!self) {
        printf("BACKGROUNDCREATE ERROR\n");
        return NULL;
    }

    self->Text = Background_Texture(index);
    if (!self->Text) {
        printf("BACKGROUNDCREATE ERROR\n");
        free(self);
        return NULL;
    }

    //两张图拼接
    int tex_width, tex_height;
    SDL_QueryTexture(self->Text, NULL, NULL, &tex_width, &tex_height);
    self->Dest1.x = 0;
    self->Dest1.y = 0;
    self->Dest1.w = tex_width;
    self->Dest1.h = tex_height;
    self->Dest2.x = tex_width;
    self->Dest2.y = 0;
    self->Dest2.w = tex_width;
    self->Dest2.h = tex_height;

    self->SpeedMultiplier = SpeedMultiplier;
    return self;
}

void Background_Update(Background *self, float base_speed)
{
    if (!self || !self->Text) return;

    int actual_speed = base_speed * self->SpeedMultiplier;
    self->Dest1.x -= actual_speed;
    self->Dest2.x -= actual_speed;

    //第一张移出屏幕放到第二张右边
    if (self->Dest1.x <= -self->Dest1.w) {
        self->Dest1.x = self->Dest2.x + self->Dest2.w;
    }
    //同理
    if (self->Dest2.x <= -self->Dest2.w) {
        self->Dest2.x = self->Dest1.x + self->Dest1.w;
    }
}

void Background_Draw(SDL_Renderer *renderer, Background *self)
{
    if (!self || !self->Text || !renderer) return;

    SDL_RenderCopy(renderer, self->Text, NULL, &(self->Dest1));
    SDL_RenderCopy(renderer, self->Text, NULL, &(self->Dest2));
}

void Destroy_Background(Background *self)
{
    if (!self) return;
    free(self);
}