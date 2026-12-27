#include "global.h"
#include "challenge_gimmicks.h"
#include "game_options.h"
#include "battle.h"
#include "constants/opponents.h"
#include "constants/battle.h"
#include "constants/battle_string_ids.h"

bool8 gChallengeGimmickPlayerItemsDisabled = FALSE;
bool8 gChallengeGimmickRuthlessSandstorm = FALSE;

static bool8 IsTrainerInList(u16 trainerId, const u16 *list, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++)
    {
        if (list[i] == trainerId)
            return TRUE;
    }
    return FALSE;
}

static const u16 sRoxanneTrainers[] =
{
    TRAINER_ROXANNE_1, TRAINER_ROXANNE_2, TRAINER_ROXANNE_3, TRAINER_ROXANNE_4, TRAINER_ROXANNE_5,
};

static const u16 sBrawlyTrainers[] =
{
    TRAINER_BRAWLY_1, TRAINER_BRAWLY_2, TRAINER_BRAWLY_3, TRAINER_BRAWLY_4, TRAINER_BRAWLY_5,
};

static const u16 sShaylaTrainers[] =
{
    TRAINER_WATTSON_1, TRAINER_WATTSON_2, TRAINER_WATTSON_3, TRAINER_WATTSON_4, TRAINER_WATTSON_5,
};

static const u16 sArgilTrainers[] =
{
    TRAINER_FLANNERY_1, TRAINER_FLANNERY_2, TRAINER_FLANNERY_3, TRAINER_FLANNERY_4, TRAINER_FLANNERY_5,
};

static const u16 sReynaTrainers[] =
{
    TRAINER_WINONA_1, TRAINER_WINONA_2, TRAINER_WINONA_3, TRAINER_WINONA_4, TRAINER_WINONA_5,
};

static const u16 sMayGymTrainers[] =
{
    TRAINER_NORMAN_1, TRAINER_NORMAN_2, TRAINER_NORMAN_3, TRAINER_NORMAN_4, TRAINER_NORMAN_5,
};

static const u16 sZinniaTrainers[] =
{
    TRAINER_JUAN_1, TRAINER_JUAN_2, TRAINER_JUAN_3, TRAINER_JUAN_4, TRAINER_JUAN_5,
};

static const u16 sTateAndLizaTrainers[] =
{
    TRAINER_TATE_AND_LIZA_1, TRAINER_TATE_AND_LIZA_2, TRAINER_TATE_AND_LIZA_3,
    TRAINER_TATE_AND_LIZA_4, TRAINER_TATE_AND_LIZA_5,
};

static void SetPermanentBattleWeather(u32 weather)
{
    gBattleWeather = weather;
    gBattleStruct->weatherDuration = 0;
}

static void SetPermanentOpponentSideStatus(u32 status, u16 *timer)
{
    gSideStatuses[B_SIDE_OPPONENT] |= status;
    *timer = 0;
}

static void ApplyChallengeGimmickForTrainer(u16 trainerId,
                                           struct StartingStatuses *statusOpponentA,
                                           struct StartingStatuses *statusOpponentB)
{
    struct StartingStatuses *status = statusOpponentA;

    (void)statusOpponentB;

    if (!GameOptions_GymGimmicksEnabled())
        return;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return;

    if (IsTrainerInList(trainerId, sRoxanneTrainers, ARRAY_COUNT(sRoxanneTrainers)))
    {
        SetPermanentBattleWeather(B_WEATHER_SANDSTORM);
        return;
    }

    if (IsTrainerInList(trainerId, sBrawlyTrainers, ARRAY_COUNT(sBrawlyTrainers)))
    {
        SetPermanentOpponentSideStatus(SIDE_STATUS_REFLECT, &gSideTimers[B_SIDE_OPPONENT].reflectTimer);
        return;
    }

    if (IsTrainerInList(trainerId, sArgilTrainers, ARRAY_COUNT(sArgilTrainers)))
    {
        gFieldStatuses |= STATUS_FIELD_GRAVITY;
        status->spikesPlayerL3 = TRUE;
        return;
    }

    if (IsTrainerInList(trainerId, sShaylaTrainers, ARRAY_COUNT(sShaylaTrainers)))
    {
        SetPermanentBattleWeather(B_WEATHER_RAIN_NORMAL);
        return;
    }

    if (IsTrainerInList(trainerId, sReynaTrainers, ARRAY_COUNT(sReynaTrainers)))
    {
        status->stickyWebPlayer = TRUE;
        return;
    }

    if (IsTrainerInList(trainerId, sMayGymTrainers, ARRAY_COUNT(sMayGymTrainers)))
    {
        status->mistyTerrain = TRUE;
        return;
    }

    if (IsTrainerInList(trainerId, sTateAndLizaTrainers, ARRAY_COUNT(sTateAndLizaTrainers)))
    {
        status->psychicTerrain = TRUE;
        return;
    }

    if (IsTrainerInList(trainerId, sZinniaTrainers, ARRAY_COUNT(sZinniaTrainers)))
    {
        status->magicRoom = TRUE;
        gChallengeGimmickPlayerItemsDisabled = TRUE;
        return;
    }

    if (trainerId == TRAINER_SIDNEY)
    {
        SetPermanentOpponentSideStatus(SIDE_STATUS_MIST, &gSideTimers[B_SIDE_OPPONENT].mistTimer);
        SetPermanentOpponentSideStatus(SIDE_STATUS_SAFEGUARD, &gSideTimers[B_SIDE_OPPONENT].safeguardTimer);
        return;
    }

  // Flannery (E4 slot; Phoebe's room in vanilla layout)
    if (trainerId == TRAINER_PHOEBE)
    {
        SetPermanentBattleWeather(B_WEATHER_SUN_PRIMAL);
        return;
    }

  // Wallace (E4; Glacia's room in vanilla layout)
    if (trainerId == TRAINER_GLACIA)
    {
        SetPermanentBattleWeather(B_WEATHER_RAIN_PRIMAL);
        return;
    }

  // Steven (E4; Drake's room / Meteor Falls)
    if (trainerId == TRAINER_DRAKE || trainerId == TRAINER_STEVEN)
    {
        gChallengeGimmickRuthlessSandstorm = TRUE;
        SetPermanentBattleWeather(B_WEATHER_SANDSTORM);
        return;
    }

  // Winona as Champion (Champion room uses TRAINER_WALLACE in this project)
    if (trainerId == TRAINER_WALLACE)
    {
        SetPermanentBattleWeather(B_WEATHER_STRONG_WINDS);
        return;
    }
}

void GameOptions_ClearChallengeGimmickBattleState(void)
{
    gChallengeGimmickPlayerItemsDisabled = FALSE;
    gChallengeGimmickRuthlessSandstorm = FALSE;
}

void GameOptions_ApplyChallengeGimmicksForBattle(u16 opponentA, u16 opponentB,
                                               struct StartingStatuses *statusOpponentA,
                                               struct StartingStatuses *statusOpponentB)
{
    GameOptions_ClearChallengeGimmickBattleState();
    ApplyChallengeGimmickForTrainer(opponentA, statusOpponentA, statusOpponentB);

    if (opponentB != 0xFFFF && opponentB != opponentA)
        ApplyChallengeGimmickForTrainer(opponentB, statusOpponentB, statusOpponentA);
}

bool8 GameOptions_ShouldDisableBattlerHoldEffect(enum BattlerId battler)
{
    if (gChallengeGimmickPlayerItemsDisabled && GetBattlerSide(battler) == B_SIDE_PLAYER)
        return TRUE;
    return FALSE;
}
