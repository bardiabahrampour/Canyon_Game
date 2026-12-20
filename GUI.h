
#pragma once

#include "Sprite.h"
#include <stdexcept>
#include <string>
#include <unordered_map>

class GUIException : public std::runtime_error {
public:
    GUIException(const std::string& what)
        : std::runtime_error("GUI Runtime Error: " + what)
    {
    }
};

enum class GUIState {
    MAIN_MENU,
    IN_GAME,
    PAUSE_MENU,
    NONE
};

enum class GUITextStyle {
    Title,
    Heading,
    SmallHeading,
    Info
};

class GUI {
private:
    struct CachedText {
        Texture2D texture {};
        Vector2 size {};
    };

    GUIState gui_state = GUIState::NONE;
    GUIState prev_state = gui_state;

    Sprite Background;
    SpriteBuffer buff;

    Font default_font {};

    std::unordered_map<std::string, CachedText> text_cache;

    void Render(Sprite& spr);

public:
    GUI() = default;
    ~GUI();

    GUI(const GUI&) = delete;
    GUI& operator=(const GUI&) = delete;

    void Init();
    void Update(SpriteBuffer& gui_buff);

    void MainMenu();
    void InGame();

    void Text(const std::string& text, GUITextStyle text_style);

    void ClearCache();
};
