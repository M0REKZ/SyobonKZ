#ifndef SYOBON_CONFIG_H
#define SYOBON_CONFIG_H

#include <set>
#include "global_vars.h"

//+KZ: for config and save data

void SaveConfig();
void LoadConfig();

struct SSyobonGameLevel
{
    EShobonActionGame Game;
    int World;
    int Level;

    inline bool operator==(const SSyobonGameLevel& other) const
    {
        return (
            this->Game == other.Game &&
            this->World == other.World &&
            this->Level == other.Level
        );
    }

    inline bool operator<(const SSyobonGameLevel& other) const
    {
        return (
            this->Game < other.Game ||
            this->World < other.World ||
            this->Level < other.Level
        );
    }
};

struct SConfig
{
    enum class ERenderMode : int
    {
        PIXELART = 0,
        NEAREST = 1,
    };
    std::set<SSyobonGameLevel> LevelsFinished;
    int Fullscreen = false;
    int BetterGraphics = true; //use some better graphics/animations like in other versions
    ERenderMode RenderMode = ERenderMode::PIXELART;
};

extern SConfig SyobonGlobalConfig;


#endif
