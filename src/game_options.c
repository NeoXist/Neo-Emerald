#include "global.h"
#include "game_options.h"
#include "challenge_gimmicks.h"
#include "event_data.h"
#include "item.h"
#include "field_weather.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/weather.h"

static struct GameOptions sGameOptions;

static void GameOptions_Load(void)
{
    GameOptions_LoadFromSave(&sGameOptions);
}

static void GameOptions_Store(void)
{
    GameOptions_SaveToSave(&sGameOptions);
}

void GameOptions_InitDefaults(void)
{
    sGameOptions.difficulty = GAME_DIFF_NORMAL;
    sGameOptions.evsEnabled = GAME_OPTION_OFF;
    sGameOptions.levelCapsEnabled = GAME_OPTION_OFF;
    sGameOptions.doubleExpEnabled = GAME_OPTION_OFF;
    sGameOptions.gymGimmicksEnabled = GAME_OPTION_OFF;
    sGameOptions.trainerIvMode = TRAINER_IV_NORMAL;
    sGameOptions.infiniteMoney = GAME_OPTION_OFF;
    sGameOptions.infiniteRareCandy = GAME_OPTION_OFF;
    GameOptions_Store();
}

void GameOptions_LoadFromSave(struct GameOptions *dst)
{
    const struct GameOptions *src = &gSaveBlock2Ptr->gameOptions;

    dst->difficulty = src->difficulty;
    dst->evsEnabled = src->evsEnabled;
    dst->levelCapsEnabled = src->levelCapsEnabled;
    dst->doubleExpEnabled = src->doubleExpEnabled;
    dst->gymGimmicksEnabled = src->gymGimmicksEnabled;
    dst->trainerIvMode = src->trainerIvMode;
    dst->infiniteMoney = src->infiniteMoney;
    dst->infiniteRareCandy = src->infiniteRareCandy;

    if (dst->difficulty > GAME_DIFF_HARD)
        dst->difficulty = GAME_DIFF_NORMAL;
    if (dst->trainerIvMode > TRAINER_IV_ZERO)
        dst->trainerIvMode = TRAINER_IV_NORMAL;
}

void GameOptions_SaveToSave(const struct GameOptions *src)
{
    gSaveBlock2Ptr->gameOptions = *src;
}

bool8 GameOptions_DifficultyLocked(void)
{
    return FlagGet(FLAG_DEFEATED_RIVAL_ROUTE103);
}

enum GameDifficulty GameOptions_GetDifficulty(void)
{
    GameOptions_Load();
    if (sGameOptions.difficulty > GAME_DIFF_HARD)
        return GAME_DIFF_NORMAL;
    return sGameOptions.difficulty;
}

void GameOptions_SetDifficulty(enum GameDifficulty difficulty)
{
    GameOptions_Load();
    if (difficulty > GAME_DIFF_HARD)
        difficulty = GAME_DIFF_NORMAL;
    sGameOptions.difficulty = difficulty;
    GameOptions_Store();
    GameOptions_SyncRareCandyKeyItem();
}

bool8 GameOptions_EvsEnabled(void)
{
    if (GameOptions_GetDifficulty() == GAME_DIFF_HARD)
        return FALSE;
    GameOptions_Load();
    return sGameOptions.evsEnabled;
}

bool8 GameOptions_LevelCapsEnabled(void)
{
    if (GameOptions_GetDifficulty() == GAME_DIFF_HARD)
        return TRUE;
    GameOptions_Load();
    return sGameOptions.levelCapsEnabled;
}

bool8 GameOptions_DoubleExpEnabled(void)
{
    if (GameOptions_GetDifficulty() == GAME_DIFF_HARD)
        return FALSE;
    GameOptions_Load();
    return sGameOptions.doubleExpEnabled;
}

bool8 GameOptions_GymGimmicksEnabled(void)
{
    GameOptions_Load();
    return sGameOptions.gymGimmicksEnabled;
}

enum TrainerIvMode GameOptions_GetTrainerIvMode(void)
{
    if (GameOptions_GetDifficulty() == GAME_DIFF_HARD)
        return TRAINER_IV_MAX;
    GameOptions_Load();
    if (sGameOptions.trainerIvMode > TRAINER_IV_ZERO)
        return TRAINER_IV_NORMAL;
    return sGameOptions.trainerIvMode;
}

bool8 GameOptions_InfiniteMoneyEnabled(void)
{
    if (GameOptions_GetDifficulty() == GAME_DIFF_HARD)
        return FALSE;
    GameOptions_Load();
    return sGameOptions.infiniteMoney;
}

bool8 GameOptions_InfiniteRareCandyEnabled(void)
{
    if (GameOptions_GetDifficulty() == GAME_DIFF_HARD)
        return TRUE;
    GameOptions_Load();
    return sGameOptions.infiniteRareCandy;
}

void GameOptions_SyncRareCandyKeyItem(void)
{
    if (GameOptions_InfiniteRareCandyEnabled())
    {
        if (!CheckBagHasItem(ITEM_INFINITE_RARE_CANDY, 1))
            AddBagItem(ITEM_INFINITE_RARE_CANDY, 1);
    }
    else if (CheckBagHasItem(ITEM_INFINITE_RARE_CANDY, 1))
    {
        RemoveBagItem(ITEM_INFINITE_RARE_CANDY, 1);
    }
}

void ApplyGymGimmickIfEnabled(void)
{
    // Field weather preview for indoor gyms (battle applies the same weather via challenge_gimmicks.c).
    if (!GameOptions_GymGimmicksEnabled())
        return;

    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_RUSTBORO_CITY_GYM)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_RUSTBORO_CITY_GYM))
    {
        SetCurrentAndNextWeatherNoDelay(WEATHER_SANDSTORM);
    }
}

// Menu integration: read/write full struct for the Challenge options page.
void GameOptions_LoadMenuState(struct GameOptions *dst)
{
    GameOptions_LoadFromSave(dst);
}

void GameOptions_SaveMenuState(const struct GameOptions *src)
{
    GameOptions_SaveToSave(src);
    memcpy(&sGameOptions, src, sizeof(sGameOptions));
    GameOptions_SyncRareCandyKeyItem();
}

void GameOptions_SetMenuField(struct GameOptions *options, u8 fieldId, u8 value)
{
    switch (fieldId)
    {
    case 0:
        options->difficulty = value;
        break;
    case 1:
        options->evsEnabled = value;
        break;
    case 2:
        options->levelCapsEnabled = value;
        break;
    case 3:
        options->doubleExpEnabled = value;
        break;
    case 4:
        options->gymGimmicksEnabled = value;
        break;
    case 5:
        options->trainerIvMode = value;
        break;
    case 6:
        options->infiniteMoney = value;
        break;
    case 7:
        options->infiniteRareCandy = value;
        break;
    }
}
