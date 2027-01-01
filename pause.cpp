#include "sdl_includer.h"
#include "global_vars.h"
#include "main.h"
#include "pause.h"
#include "title.h"
#include "config.h"
#include "loadg.h"
#include "player.h"

const char *pPauseLabels[] = {
    "Resume",
    "Options",
    "Title screen",
    "Quit",
    nullptr,
};

const char *pTitleLabels[] = {
    "Resume",
    "Options",
    "Quit",
    nullptr,
};

const char *pBetterSpritesONText = "Use better sprites: ON";
const char *pBetterSpritesOFFText = "Use better sprites: OFF";

const char *pRenderingModeNearest = "Render mode (Requires restart): Nearest";
const char *pRenderingModeLinear = "Render mode (Requires restart): Linear";

const char *pFixBadStarsON = "Fix Bad Star Enemy: ON";
const char *pFixBadStarsOFF = "Fix Bad Star Enemy: OFF";

const char *pOptionsLabels[] = {
    "Toggle fullscreen",
    pBetterSpritesONText,
    #ifdef SYOBONKZ_USE_SDL3
    pRenderingModeLinear,
    #endif
    pFixBadStarsON,
    "Save changes",
    nullptr,
};

const char *pLevelSelectSA_1_AND_2[] = {
    "Shobon Action Level 1",
    "Shobon Action Level 2",
    "Shobon Action Level 3",
    "Shobon Action Level 4",
    "Bluvel Shobon Action Level 1",
    "Bluvel Shobon Action Level 2",
    "Bluvel Shobon Action Level 3",
    "Bluvel Shobon Action Level 4",
    "Bluvel Shobon Action \"Special Level\"",
    "Mysterious Dungeon",
    nullptr,
};

const char *pLevelSelectSA_3[] = {
    "Syobon Action 3 Level 1",
    "Syobon Action 3 Level 2",
    "Syobon Action 3 Level 3",
    "Syobon Action 3 Level 4",
    "Syobon Action 3 Level 5",
    nullptr,
};

const char *pLevelSelectSAJAM[] = {
    "Syobon Action JAM",
    nullptr,
};

const char *pLevelSelectKaizoSyobon[] = {
    "Empty Overworld",
    "Deserted Underground",
    "Trees Madness",
    "Castle Of Tricks",
    nullptr,
};

const char *pLevelSelectSyobonKZTrueAction[] = {
    "Level 1",
    "Level 2",
    "Level 3",
    "Level 4",
    nullptr,
};

const char *pNotActuallyLevelSelectSyobonKZCredits[] = {
    "SyobonKZ:",
    "Mod By +KZ",
    "m0rekz.github.io",
    "Based on OpenSyobonAction RC3",
    "Games Credits:",
    "Shobon Action by Chiku (ちく)",
    "Shobon Action (Modified) by Bluvel",
    "Syobon Action 3 by DakaArts",
    "Syobon Action JAM by StudsX",
    "Kaizo Syobon by Zokalal",
    "OpenSyobonAction Credits:",
    "Mathew Velasquez",
    "akemin-dayo",
    nullptr,
};

const char *pKillShobon[] = {
    "Yeah",
    "NO!",
    nullptr,
};

bool OptionsAvailable[] = {
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
};

bool ShowLevelAsFinished[] = {
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
    true,
};

int Offset = 0;
int CurrentSelection = 0;
bool Selected = false;
bool PauseMenuKeyPressed = false;

static ESyobonGameState prevSyobonState = (ESyobonGameState)-1;

#define PAUSE_MAX_RENDER_OPTIONS 12
#define LEVEL_SELECT_MAX_RENDER_OPTIONS 6

EPauseState PauseState = EPauseState::PAUSE;

void HandlePauseKeys()
{
    if(CheckHitKey(KEY_INPUT_UP))
    {
        if(!PauseMenuKeyPressed)
        {
            CurrentSelection--;
            if(CurrentSelection < 0)
            {
                CurrentSelection = 0;
                const char ** pcurrent_labels = GetCurrentLabels();
                if(pcurrent_labels)
                {
                    while(pcurrent_labels[CurrentSelection])
                    {
                        CurrentSelection++;
                    }
                    if(CurrentSelection > 0)
                        CurrentSelection--;
                }
            }
            AdjustOffset();
        }
        PauseMenuKeyPressed = true;
    }
    else if(CheckHitKey(KEY_INPUT_DOWN))
    {
        if(!PauseMenuKeyPressed)
        {
            CurrentSelection++;
            const char ** pcurrent_labels = GetCurrentLabels();
            if(!pcurrent_labels || (pcurrent_labels && !pcurrent_labels[CurrentSelection]))
            {
                CurrentSelection = 0;
            }
            AdjustOffset();
        }
        PauseMenuKeyPressed = true;
    }
    else if(CheckHitKey(KEY_INPUT_Z) || CheckHitKey(KEY_INPUT_RETURN))
    {
        if(!PauseMenuKeyPressed)
            Selected = true;
        else
            Selected = false;
        PauseMenuKeyPressed = true;
    }
    else
    {
        Selected = false;
        PauseMenuKeyPressed = false;
    }
}

void AdjustOffset()
{
    if(CurrentSelection < Offset)
    {
        Offset = CurrentSelection;
    }
    else if(CurrentSelection >= Offset + GetCurrentMaxRenderOptions())
    {
        Offset = CurrentSelection - (GetCurrentMaxRenderOptions() - 1);
    }
}

void ResetSelection()
{
    Selected = false;
    CurrentSelection = 0;
    Offset = 0;
}

const char ** GetCurrentLabels()
{
    if(PauseState == EPauseState::PAUSE)
    {
        if(prevSyobonState == ESyobonGameState::TITLE)
            return pTitleLabels;
        else
            return pPauseLabels;
    }
    else if(PauseState == EPauseState::OPTIONS)
    {
        return pOptionsLabels;
    }
    else if(PauseState == EPauseState::LEVEL_SELECT)
    {
        switch (currentGame)
        {
        case EShobonActionGame::SHOBON_ACTION_1_AND_2:
            return pLevelSelectSA_1_AND_2;
            break;
        case EShobonActionGame::SYOBON_ACTION_3:
            return pLevelSelectSA_3;
            break;
        case EShobonActionGame::SYOBON_ACTION_JAM:
            return pLevelSelectSAJAM;
            break;
        case EShobonActionGame::KAIZO_SYOBON:
            return pLevelSelectKaizoSyobon;
            break;
        case EShobonActionGame::SYOBONKZ_TRUE_ACTION:
            return pLevelSelectSyobonKZTrueAction;
            break;

        //SyobonKZ Credits
        case EShobonActionGame::SYOBONKZ_CREDITS:
            return pNotActuallyLevelSelectSyobonKZCredits;
            break;
        }
    }
    else if(PauseState == EPauseState::KILL_CONFIRM)
    {
        return pKillShobon;
    }
    return nullptr;
}

int GetCurrentMaxRenderOptions()
{
    //for now just PAUSE_MAX_RENDER_OPTIONS
    if(PauseState == EPauseState::LEVEL_SELECT)
        return LEVEL_SELECT_MAX_RENDER_OPTIONS;
    return PAUSE_MAX_RENDER_OPTIONS;
}

void TogglePauseState(EPauseState state)
{
    if(SyobonState != ESyobonGameState::PAUSE)
    {
        prevSyobonState = SyobonState;
        SyobonState = ESyobonGameState::PAUSE;
        PauseMenuKeyPressed = true;
        ChangeToPauseState(state);
    }
    else
    {
        SyobonState = prevSyobonState;
    }
}

void ChangeToPauseState(EPauseState newstate)
{
    PauseState = newstate;
    ResetSelection();

    switch (newstate)
    {
    case EPauseState::LEVEL_SELECT:
        for(auto &showasfinished : ShowLevelAsFinished)
        {
            showasfinished = false;
        }
        for(auto &optionavailable : OptionsAvailable)
        {
            optionavailable = false;
        }

        //level 1 is always available for games
        OptionsAvailable[0] = currentGame != EShobonActionGame::SYOBONKZ_CREDITS ? true : false;
        OptionsAvailable[8] = currentGame == EShobonActionGame::SHOBON_ACTION_1_AND_2 ? true : false;

        // Random Dungeon is always available in Shobon action 1 & 2
        OptionsAvailable[9] = currentGame == EShobonActionGame::SHOBON_ACTION_1_AND_2 ? true : false;
        ShowLevelAsFinished[9] = currentGame == EShobonActionGame::SHOBON_ACTION_1_AND_2 ? true : false;

        //check for finished levels
        for(auto finishedlevel : SyobonGlobalConfig.LevelsFinished)
        {
            if(finishedlevel.Game != currentGame)
                continue;
            
            switch (currentGame)
            {
            case EShobonActionGame::SHOBON_ACTION_1_AND_2:
            
                //Syobon Action 1
                for(int lvl = 1; lvl < 5; lvl++)
                {
                    if(finishedlevel.World == 1 && finishedlevel.Level == lvl)
                    {
                        OptionsAvailable[lvl] = true;
                        ShowLevelAsFinished[lvl - 1] = true;
                    }
                }

                //Syobon Action 2
                for(int lvl = 1; lvl < 5; lvl++)
                {
                    if(finishedlevel.World == 2 && finishedlevel.Level == lvl)
                    {
                        OptionsAvailable[lvl + 4] = true;
                        ShowLevelAsFinished[lvl + 3] = true;
                    }
                }

                // Syobon Action 2 level 9
                if(finishedlevel.World == 3 && finishedlevel.Level == 1)
                {
                    OptionsAvailable[8] = true;
                    ShowLevelAsFinished[8] = true;
                }
                break;
            
            case EShobonActionGame::SYOBON_ACTION_3:
                for(int lvl = 1; lvl < 6; lvl++)
                {
                    if(finishedlevel.World == 1 && finishedlevel.Level == lvl)
                    {
                        OptionsAvailable[lvl] = true;
                        ShowLevelAsFinished[lvl - 1] = true;
                    }
                }
                break;
            case EShobonActionGame::KAIZO_SYOBON:
                for(int lvl = 1; lvl < 5; lvl++)
                {
                    if(finishedlevel.World == 1 && finishedlevel.Level == lvl)
                    {
                        OptionsAvailable[lvl] = true;
                        ShowLevelAsFinished[lvl - 1] = true;
                    }
                }
                break;
            case EShobonActionGame::SYOBON_ACTION_JAM: 
                if(finishedlevel.World == 1 && finishedlevel.Level == 1)
                {
                    ShowLevelAsFinished[0] = true;
                }
                break;
            case EShobonActionGame::SYOBONKZ_TRUE_ACTION:
                for(int lvl = 1; lvl < 5; lvl++)
                {
                    if(finishedlevel.World == 1 && finishedlevel.Level == lvl)
                    {
                        OptionsAvailable[lvl] = true;
                        ShowLevelAsFinished[lvl - 1] = true;
                    }
                }
                break;
            case EShobonActionGame::SYOBONKZ_CREDITS:
                break;
            }
        }

        break;
    
    default:
        for(auto &optionavailable : OptionsAvailable)
        {
            optionavailable = true;
        }
        break;
    }
}

void HandlePauseState()
{
    //TODO: this should be done only 1 time, not every loop
    if(PauseState == EPauseState::OPTIONS)
    {
        int i = 1;
        pOptionsLabels[i] = SyobonGlobalConfig.BetterGraphics ? pBetterSpritesONText : pBetterSpritesOFFText;
        i++;
        #ifdef SYOBONKZ_USE_SDL3
        pOptionsLabels[i] = SyobonGlobalConfig.RenderMode == SConfig::ERenderMode::NEAREST ? pRenderingModeNearest : pRenderingModeLinear;
        i++;
        #endif
        pOptionsLabels[i] = SyobonGlobalConfig.FixBadStars ? pFixBadStarsON : pFixBadStarsOFF;
        i++;
    }

    HandlePauseKeys();

    if(Selected)
    {

        #define SELECTED_LABEL(text) (!strncmp(pcurrent_labels[CurrentSelection], text, sizeof(text)))

        const char ** pcurrent_labels = GetCurrentLabels();
        if(pcurrent_labels && pcurrent_labels[CurrentSelection])
        {
            if(PauseState == EPauseState::PAUSE)
            {
                if(SELECTED_LABEL("Quit"))
                {
                    SyobonQuit = 3;
                }
                else if(SELECTED_LABEL("Resume") || SELECTED_LABEL("Save changes"))
                {
                    if(SELECTED_LABEL("Save changes"))
                        SaveConfig();
                    TogglePauseState(EPauseState::PAUSE);
                    TitleWaitToReleaseKey();
                }
                else if(SELECTED_LABEL("Title screen"))
                {
                    TogglePauseState(EPauseState::PAUSE);
                    GoToTitleScreen();
                    TitleWaitToReleaseKey();
                }
                else if(SELECTED_LABEL("Options"))
                {
                    PauseState = EPauseState::OPTIONS;
                    ResetSelection();
                }
            }
            else if(PauseState == EPauseState::OPTIONS)
            {
                if(SELECTED_LABEL("Return") || SELECTED_LABEL("Save changes"))
                {
                    if(SELECTED_LABEL("Save changes"))
                        SaveConfig();
                    PauseState = EPauseState::PAUSE;
                    ResetSelection();
                }
                else if(SELECTED_LABEL("Toggle fullscreen"))
                {
                    SyobonKZToggleFullscreen();
                }
                else if(SELECTED_LABEL("Use better sprites: ON"))
                {
                    SyobonGlobalConfig.BetterGraphics = false;
                }
                else if(SELECTED_LABEL("Use better sprites: OFF"))
                {
                    SyobonGlobalConfig.BetterGraphics = true;
                }
                else if(SELECTED_LABEL("Render mode (Requires restart): Linear"))
                {
                    SyobonGlobalConfig.RenderMode = SConfig::ERenderMode::NEAREST;
                }
                else if(SELECTED_LABEL("Render mode (Requires restart): Nearest"))
                {
                    SyobonGlobalConfig.RenderMode = SConfig::ERenderMode::LINEAR;
                }
                else if(SELECTED_LABEL("Fix Bad Star Enemy: ON"))
                {
                    SyobonGlobalConfig.FixBadStars = false;
                }
                else if(SELECTED_LABEL("Fix Bad Star Enemy: OFF"))
                {
                    SyobonGlobalConfig.FixBadStars = true;
                }
            }
            else if(PauseState == EPauseState::LEVEL_SELECT)
            {
                bool startgame = false;

                if(OptionsAvailable[CurrentSelection])
                {
                    //get level from selection
                    switch(currentGame)
                    {
                    case EShobonActionGame::SHOBON_ACTION_1_AND_2:
                        if(CurrentSelection >= 0 && CurrentSelection < 4)
                        {
                            SyobonWorld = 1;
                            SyobonLevel = CurrentSelection + 1;
                            SyobonSection = 0;
                        }
                        else if(CurrentSelection >= 4 && CurrentSelection < 8)
                        {
                            SyobonWorld = 2;
                            SyobonLevel = CurrentSelection - 3;
                            SyobonSection = 0;
                        }
                        else if(CurrentSelection == 8)
                        {
                            SyobonWorld = 3;
                            SyobonLevel = 1;
                            SyobonSection = 0;
                        }
                        //random dungeon
                        else if(CurrentSelection == 9)
                        {
                            SyobonRandomMode = 1;

                            //start in first level
                            SyobonWorld = 1;
                            SyobonLevel = 1;
                            SyobonSection = 0;
                        }
                        break;
                    case EShobonActionGame::SYOBON_ACTION_3:
                        if(CurrentSelection >= 0 && CurrentSelection < 5)
                        {
                            SyobonWorld = 1;
                            SyobonLevel = CurrentSelection + 1;
                            SyobonSection = 0;
                        }
                        break;
                    case EShobonActionGame::KAIZO_SYOBON:
                        if(CurrentSelection >= 0 && CurrentSelection < 4)
                        {
                            SyobonWorld = 1;
                            SyobonLevel = CurrentSelection + 1;
                            SyobonSection = 0;
                        }
                        break;
                    case EShobonActionGame::SYOBON_ACTION_JAM:
                        if(CurrentSelection == 0)
                        {
                            SyobonWorld = 1;
                            SyobonLevel = 1;
                            SyobonSection = 0;
                        }
                        break;
                    case EShobonActionGame::SYOBONKZ_TRUE_ACTION:
                        if(CurrentSelection >= 0 && CurrentSelection < 4)
                        {
                            SyobonWorld = 1;
                            SyobonLevel = CurrentSelection + 1;
                            SyobonSection = 0;
                        }
                        break;

                    //should never be handled
                    case EShobonActionGame::SYOBONKZ_CREDITS:
                        break;
                    }

                    startgame = true;
                }

                if(startgame)
                {
                    SyobonStartGame = true;
                    TogglePauseState(EPauseState::PAUSE);
                    TitleWaitToReleaseKey();
                }
            }
            else if(PauseState == EPauseState::KILL_CONFIRM)
            {
                if(SELECTED_LABEL("Yeah"))
                {
                    if (PlayerHealth >= 1)
                        PlayerHealth = 0;
                    if (SyobonSection >= 5)
                    {
                        SyobonSection = 0;
                        stagepoint = 0;
                    }
                }
                
                TogglePauseState(EPauseState::PAUSE);
                TitleWaitToReleaseKey();
            }
        }
    }
}

void RenderPauseState()
{
    setc0();
    FillScreen();
    setc1();

    if(PauseState == EPauseState::LEVEL_SELECT)
    {
        if(currentGame == EShobonActionGame::SYOBONKZ_CREDITS)
            DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - ((sizeof("Credits:") - 1) * 9) / 2, 30, "Credits:", color);
        else
            DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - ((sizeof("Select level:") - 1) * 9) / 2, 30, "Select level:", color);
    }
    else if(PauseState == EPauseState::KILL_CONFIRM)
    {
        DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - ((sizeof("Are you sure you want to kill Shobon?") - 1) * 9) / 2, 50, "Are you sure you want to kill Shobon?", color);
    }
    else
        DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - ((sizeof("Paused") - 1) * 9) / 2, 50, "Paused", color);

    const char ** pcurrent_labels = GetCurrentLabels();
    if(pcurrent_labels)
    {
        int optionYsize = 30;

        if(PauseState == EPauseState::LEVEL_SELECT)
            optionYsize = 50;

        if(Offset)
            DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - (9) / 2, 100 - (optionYsize - 5), "Λ", color);

        bool drawdownarrow = true;
        for(int i = Offset; i < Offset + GetCurrentMaxRenderOptions(); i++)
        {
            if(!pcurrent_labels[i]) // nullptr
            {
                drawdownarrow = false;
                break;
            }

            if(!pcurrent_labels[i][0]) // '\0'
                continue;

            if(!OptionsAvailable[i])
            {
                setcolor(100,100,100);
            }
            else
            {
                setc1();
            }

            int ypos = i - Offset;

            DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - (strlen(pcurrent_labels[i]) * 9) / 2, 100 + (ypos * optionYsize), pcurrent_labels[i], color);
            if(PauseState == EPauseState::LEVEL_SELECT)
            {
                int x = -10;
                int y = (100 - optionYsize / 3) + (ypos * optionYsize);
                if(CurrentSelection == i)
                    SyobonKZRectangleColor(screen, x, y, x + 500, y + optionYsize, color);

                SDL_Surface * psurf = Sliced_GFX_KZ[4];
                if(ShowLevelAsFinished[i])
                    psurf = Sliced_GFX_KZ[2];
                else if(OptionsAvailable[i])
                    psurf = Sliced_GFX_KZ[3];

                SyobonKZDrawGraphScaled(30, y + (optionYsize/2 - psurf->h), 2, 2, psurf);
            }
            else
            {
                if(CurrentSelection == i)
                {
                    DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - ((strlen(pcurrent_labels[i]) + 5) * 9) / 2, 100 + (ypos * optionYsize), "->", color);
                    DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 + ((strlen(pcurrent_labels[i])) * 9) / 2, 100 + (ypos * optionYsize), "<-", color);
                }
            }
        }
        if(drawdownarrow && pcurrent_labels[(Offset + GetCurrentMaxRenderOptions())])
            DrawString(SYOBONKZ_SCREEN_SIZE_X / 2 - (9) / 2, 100 + (GetCurrentMaxRenderOptions() * optionYsize - 5), "V", color);
    }
}
