
#include "Sprite.h"
#include <stdexcept>

Sprite::Sprite(Texture2D t, int x, int y, Color ti, int res)
    : tint(ti)
    , posX(static_cast<float>(x))
    , posY(static_cast<float>(y))
    , texture(t)
{
}

Sprite::Sprite(const char* str, int x, int y, Color ti, int res)
    : tint(ti)
    , posX(static_cast<float>(x))
    , posY(static_cast<float>(y))
    , texture {}
{
    if (str == nullptr)
        throw std::invalid_argument("Sprite path is null");

    Image tmp_img = LoadImage(str);

    if (tmp_img.data == nullptr)
        throw std::runtime_error("Failed to load sprite image");

    texture = LoadTextureFromImage(tmp_img);

    UnloadImage(tmp_img);

    if (texture.id == 0)
        throw std::runtime_error("Failed to create sprite texture");
}

Texture2D* Sprite::getTexture()
{
    return &texture;
}

float Sprite::getPosx()
{
    return posX;
}

float Sprite::getPosy()
{
    return posY;
}

void Sprite::setPos(float x, float y)
{
    posX = x;
    posY = y;
}

void Sprite::setPos(Vector2 p_pos)
{
    setPos(p_pos.x, p_pos.y);
}

void Sprite::setTexture(Texture2D text)
{
    texture = text;
}
