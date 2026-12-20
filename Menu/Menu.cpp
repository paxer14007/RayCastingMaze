#include "Menu.h"

#include <SDL_ttf.h>

#include <string>

namespace
{
    enum class MenuScreen
    {
        Pause,
        Settings
    };

    MenuScreen currentScreen = MenuScreen::Pause;
    int selectedOption = 0;

    constexpr int BUTTON_WIDTH = 260;
    constexpr int BUTTON_HEIGHT = 48;
    constexpr int BUTTON_GAP = 14;

    TTF_Font* titleFont = nullptr;
    TTF_Font* buttonFont = nullptr;
    bool ttfInitialized = false;

    SDL_Color WHITE       { 240, 245, 255, 255 };
    SDL_Color CYAN        {   0, 230, 200, 255 };
    SDL_Color SELECTED    {   0, 240, 210, 255 };
    SDL_Color UNSELECTED  { 180, 190, 205, 255 };

    SDL_Rect getButtonRect(int index, int centerX, int startY)
    {
        return {
            centerX - BUTTON_WIDTH / 2,
            startY + index * (BUTTON_HEIGHT + BUTTON_GAP),
            BUTTON_WIDTH,
            BUTTON_HEIGHT
        };
    }

    bool pointInside(const SDL_Rect& rect, int x, int y)
    {
        return x >= rect.x && x <= rect.x + rect.w &&
               y >= rect.y && y <= rect.y + rect.h;
    }

    // متن را با SDL_ttf به Texture تبدیل و در مختصات موردنظر رسم می‌کند.
    void drawText(
        SDL_Renderer* renderer,
        TTF_Font* font,
        const std::string& text,
        int centerX,
        int y,
        SDL_Color color)
    {
        if (!font || text.empty())
            return;

        SDL_Surface* surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
        if (!surface)
        {
            SDL_Log("TTF_RenderUTF8_Blended Error: %s", TTF_GetError());
            return;
        }

        SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
        if (!texture)
        {
            SDL_Log("SDL_CreateTextureFromSurface Error: %s", SDL_GetError());
            SDL_FreeSurface(surface);
            return;
        }

        SDL_Rect destination {
            centerX - surface->w / 2,
            y,
            surface->w,
            surface->h
        };

        SDL_RenderCopy(renderer, texture, nullptr, &destination);

        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }

    void closeMenu(bool& menuOpen)
    {
        menuOpen = false;
        currentScreen = MenuScreen::Pause;
        selectedOption = 0;
        SDL_SetRelativeMouseMode(SDL_TRUE);
    }

    void activateSelected(bool& menuOpen, bool& running)
    {
        if (currentScreen == MenuScreen::Settings)
        {
            currentScreen = MenuScreen::Pause;
            selectedOption = 0;
            return;
        }

        switch (selectedOption)
        {
            case 0: // Resume
                closeMenu(menuOpen);
                break;

            case 1: // Settings
                currentScreen = MenuScreen::Settings;
                selectedOption = 0;
                break;

            case 2: // Exit
                running = false;
                break;
        }
    }

    int getOptionCount()
    {
        return currentScreen == MenuScreen::Pause ? 3 : 1;
    }

    int getStartY(int windowHeight)
    {
        return windowHeight / 2 - 20;
    }
}

bool initMenu()
{
    if (TTF_Init() != 0)
    {
        SDL_Log("SDL_ttf Init Error: %s", TTF_GetError());
        return false;
    }

    ttfInitialized = true;

    // فایل فونت را باید در مسیر assets/fonts قرار بدهی.
    const char* fontPath = "assets/fonts/PressStart2P.ttf";

    titleFont = TTF_OpenFont(fontPath, 20);
    buttonFont = TTF_OpenFont(fontPath, 12);

    if (!titleFont || !buttonFont)
    {
        SDL_Log(
            "Could not load menu font '%s': %s",
            fontPath,
            TTF_GetError()
        );

        cleanupMenu();
        return false;
    }

    return true;
}

void cleanupMenu()
{
    if (titleFont)
    {
        TTF_CloseFont(titleFont);
        titleFont = nullptr;
    }

    if (buttonFont)
    {
        TTF_CloseFont(buttonFont);
        buttonFont = nullptr;
    }

    if (ttfInitialized)
    {
        TTF_Quit();
        ttfInitialized = false;
    }
}

void resetMenu()
{
    currentScreen = MenuScreen::Pause;
    selectedOption = 0;
}

void handleMenuEvent(const SDL_Event& event, bool& menuOpen, bool& running)
{
    if (!menuOpen)
        return;

    if (event.type == SDL_KEYDOWN)
    {
        if (event.key.repeat)
            return;

        if (event.key.keysym.sym == SDLK_ESCAPE)
        {
            if (currentScreen == MenuScreen::Settings)
            {
                currentScreen = MenuScreen::Pause;
                selectedOption = 0;
            }
            else
            {
                closeMenu(menuOpen);
            }
            return;
        }

        const int optionCount = getOptionCount();

        if (event.key.keysym.sym == SDLK_UP)
            selectedOption = (selectedOption - 1 + optionCount) % optionCount;

        if (event.key.keysym.sym == SDLK_DOWN)
            selectedOption = (selectedOption + 1) % optionCount;

        if (event.key.keysym.sym == SDLK_RETURN ||
            event.key.keysym.sym == SDLK_KP_ENTER ||
            event.key.keysym.sym == SDLK_SPACE)
        {
            activateSelected(menuOpen, running);
        }
    }

    if (event.type == SDL_MOUSEMOTION)
    {
        int width = 0;
        int height = 0;
        SDL_Window* window = SDL_GetMouseFocus();

        if (window)
            SDL_GetWindowSize(window, &width, &height);

        const int startY = getStartY(height);

        for (int i = 0; i < getOptionCount(); ++i)
        {
            if (pointInside(
                    getButtonRect(i, width / 2, startY),
                    event.motion.x,
                    event.motion.y))
            {
                selectedOption = i;
                break;
            }
        }
    }

    if (event.type == SDL_MOUSEBUTTONDOWN &&
        event.button.button == SDL_BUTTON_LEFT)
    {
        int width = 0;
        int height = 0;
        SDL_Window* window = SDL_GetMouseFocus();

        if (window)
            SDL_GetWindowSize(window, &width, &height);

        const int startY = getStartY(height);

        for (int i = 0; i < getOptionCount(); ++i)
        {
            if (pointInside(
                    getButtonRect(i, width / 2, startY),
                    event.button.x,
                    event.button.y))
            {
                selectedOption = i;
                activateSelected(menuOpen, running);
                break;
            }
        }
    }
}


void drawMenu(SDL_Renderer* renderer)
{
    int width = 0;
    int height = 0;

    SDL_GetRendererOutputSize(renderer, &width, &height);

    // ذخیره Blend Mode قبلی
    SDL_BlendMode previousBlendMode;
    SDL_GetRenderDrawBlendMode(renderer, &previousBlendMode);

    // رسم Overlay
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 175);

    SDL_Rect overlay = {0, 0, width, height};
    SDL_RenderFillRect(renderer, &overlay);

    // پنل منو
    const int panelWidth = 360;
    const int panelHeight =
        currentScreen == MenuScreen::Pause ? 330 : 260;

    SDL_Rect panel = {
        width / 2 - panelWidth / 2,
        height / 2 - panelHeight / 2,
        panelWidth,
        panelHeight
    };

    // پس‌زمینه پنل
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
    SDL_SetRenderDrawColor(renderer, 13, 17, 27, 255);
    SDL_RenderFillRect(renderer, &panel);

    // حاشیه پنل
    SDL_SetRenderDrawColor(renderer, 0, 220, 190, 255);
    SDL_RenderDrawRect(renderer, &panel);

    // عنوان
    const std::string title =
        currentScreen == MenuScreen::Pause ? "PAUSED" : "SETTINGS";

    drawText(
        renderer,
        titleFont,
        title,
        width / 2,
        panel.y + 35,
        CYAN
    );

    const int startY = getStartY(height);

    // دکمه‌ها
    for (int i = 0; i < getOptionCount(); ++i)
    {
        SDL_Rect button = getButtonRect(i, width / 2, startY);
        const bool selected = (i == selectedOption);

        if (selected)
            SDL_SetRenderDrawColor(renderer, 0, 105, 100, 255);
        else
            SDL_SetRenderDrawColor(renderer, 35, 42, 55, 255);

        SDL_RenderFillRect(renderer, &button);

        if (selected)
            SDL_SetRenderDrawColor(renderer, 0, 240, 210, 255);
        else
            SDL_SetRenderDrawColor(renderer, 90, 105, 120, 255);

        SDL_RenderDrawRect(renderer, &button);

        std::string label;

        if (currentScreen == MenuScreen::Settings)
            label = "BACK";
        else if (i == 0)
            label = "RESUME";
        else if (i == 1)
            label = "SETTINGS";
        else
            label = "EXIT";

        drawText(
            renderer,
            buttonFont,
            label,
            button.x + button.w / 2,
            button.y + (button.h - TTF_FontHeight(buttonFont)) / 2,
            selected ? WHITE : UNSELECTED
        );
    }

    // بازگرداندن Blend Mode قبلی
    SDL_SetRenderDrawBlendMode(renderer, previousBlendMode);
}
