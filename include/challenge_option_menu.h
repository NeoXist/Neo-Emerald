#ifndef GUARD_CHALLENGE_OPTION_MENU_H
#define GUARD_CHALLENGE_OPTION_MENU_H

#include "game_options.h"

#define CHALLENGE_MENU_CANCEL_INDEX 255

u8 ChallengeOptionMenu_GetItemCount(const struct GameOptions *options);
void ChallengeOptionMenu_DrawAll(const struct GameOptions *options, u8 selection, bool8 difficultyLocked);
void ChallengeOptionMenu_ApplyLeftRight(struct GameOptions *options, u8 selection, bool8 difficultyLocked, bool8 goRight);
const u8 *ChallengeOptionMenu_GetHeaderText(void);
const u8 *ChallengeOptionMenu_GetStandardPageHintText(void);

#endif // GUARD_CHALLENGE_OPTION_MENU_H
