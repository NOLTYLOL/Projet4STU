#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

int main(int, char**)
{
    const int version = SDL_GetVersion();
    std::cout << "SDL chargee : " << SDL_VERSIONNUM_MAJOR(version) << '.'
        << SDL_VERSIONNUM_MINOR(version) << '.'
        << SDL_VERSIONNUM_MICRO(version) << '\n';
    return 0;
}