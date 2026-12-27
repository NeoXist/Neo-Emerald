#ifndef GUARD_CHALLENGE_GIMMICKS_H
#define GUARD_CHALLENGE_GIMMICKS_H

#include "data.h"

void GameOptions_ClearChallengeGimmickBattleState(void);
void GameOptions_ApplyChallengeGimmicksForBattle(u16 opponentA, u16 opponentB,
                                               struct StartingStatuses *statusOpponentA,
                                               struct StartingStatuses *statusOpponentB);
bool8 GameOptions_ShouldDisableBattlerHoldEffect(enum BattlerId battler);

#endif // GUARD_CHALLENGE_GIMMICKS_H
