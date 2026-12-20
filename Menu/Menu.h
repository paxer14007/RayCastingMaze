#pragma once

#include <SDL.h>

// بارگذاری فونت‌های منو با SDL_ttf
bool initMenu();

// آزادسازی فونت‌ها و SDL_ttf
void cleanupMenu();

// مدیریت ورودی‌های منوی Pause
void handleMenuEvent(const SDL_Event& event, bool& menuOpen, bool& running);

// رسم منو روی تصویر بازی
void drawMenu(SDL_Renderer* renderer);

// بازنشانی منو به صفحه اصلی Pause
void resetMenu();
