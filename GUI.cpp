
#include "GUI.h"
#include "Common.h"

#include <utility>

GUI::~GUI()
{
    ClearCache();

    if (default_font.texture.id != 0)
        UnloadFont(default_font);
}

void GUI::Init()
{
    default_font = LoadFontEx("res/ui/fonts/CinzelDecorative-Regular.ttf",72,nullptr,0);

    if (default_font.texture.id == 0)
        throw GUIException("Failed to load custom font");

    _log::info(
        "Custom font loaded: chars={0}, texture={1}x{2}",
        default_font.charsCount,
        default_font.texture.width,
        default_font.texture.height);
}

void GUI::Update(SpriteBuffer& gui_buff)
{
    gui_buff = std::move(buff);
    buff.clear();
}

void GUI::Render(Sprite& spr)
{
    buff.push_back(spr);
}

void GUI::MainMenu()
{
}

void GUI::InGame()
{
}

void GUI::Text(const std::string& text, GUITextStyle text_style)
{
    if (text.empty())
        return;

    // Include style in the cache key.
    std::string key = text + "#" + std::to_string(static_cast<int>(text_style));

    auto it = text_cache.find(key);

    if (it == text_cache.end()) {
        CachedText cached {};

        Image img = ImageTextEx(
            default_font,
            text.c_str(),
            72,
            2,
            WHITE);

        if (img.data == nullptr)
            throw GUIException("Failed to generate text image");

        cached.texture = LoadTextureFromImage(img);

        UnloadImage(img);

        if (cached.texture.id == 0)
            throw GUIException("Failed to create text texture");

        cached.size = MeasureTextEx(
            default_font,
            text.c_str(),
            72,
            2);

        it = text_cache.emplace(key, cached).first;
    }

    const CachedText& cached = it->second;

    Sprite spr(
        cached.texture,
        (1920 - cached.size.x) / 2,
        50);

    Render(spr);
}

void GUI::ClearCache()
{
    for (auto& [key, cached] : text_cache) {
        if (cached.texture.id != 0)
            UnloadTexture(cached.texture);
    }

    text_cache.clear();
}
