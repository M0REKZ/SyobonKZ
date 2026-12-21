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
        LINEAR = 0,
        NEAREST = 1,
    };
    std::set<SSyobonGameLevel> LevelsFinished;
    int Fullscreen = false;
    int BetterGraphics = true; //use some better graphics/animations like in other versions
    int FixBadStars = true; //bad stars sometimes fly, its a legacy bug, but enable it by default to fix the trap in 1-3
    ERenderMode RenderMode = ERenderMode::LINEAR;
};

extern SConfig SyobonGlobalConfig;


#endif
