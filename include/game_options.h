#ifndef GUARD_GAME_OPTIONS_H
#define GUARD_GAME_OPTIONS_H

#include "gba/types.h"
#include "constants/game_options.h"

struct GameOptions
{
    u8 difficulty;
    u8 evsEnabled;
    u8 levelCapsEnabled;
    u8 doubleExpEnabled;
    u8 gymGimmicksEnabled;
    u8 trainerIvMode;
    u8 infiniteMoney;
    u8 infiniteRareCandy;
};

void GameOptions_InitDefaults(void);
void GameOptions_LoadFromSave(struct GameOptions *dst);
void GameOptions_SaveToSave(const struct GameOptions *src);

bool8 GameOptions_DifficultyLocked(void);
enum GameDifficulty GameOptions_GetDifficulty(void);
void GameOptions_SetDifficulty(enum GameDifficulty difficulty);

bool8 GameOptions_EvsEnabled(void);
bool8 GameOptions_LevelCapsEnabled(void);
bool8 GameOptions_DoubleExpEnabled(void);
bool8 GameOptions_GymGimmicksEnabled(void);
enum TrainerIvMode GameOptions_GetTrainerIvMode(void);
bool8 GameOptions_InfiniteMoneyEnabled(void);
bool8 GameOptions_InfiniteRareCandyEnabled(void);

void GameOptions_SyncRareCandyKeyItem(void);
void ApplyGymGimmickIfEnabled(void);

void GameOptions_LoadMenuState(struct GameOptions *dst);
void GameOptions_SaveMenuState(const struct GameOptions *src);
void GameOptions_SetMenuField(struct GameOptions *options, u8 fieldId, u8 value);

#endif // GUARD_GAME_OPTIONS_H
