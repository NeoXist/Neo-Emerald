// Story progress hints shown on the Start Menu bar.
// Each step's isComplete() returns TRUE once the player has finished that beat.
// The first incomplete step's hint is shown as the current "next step".

#ifndef GUARD_DATA_PROGRESS_HINTS_H
#define GUARD_DATA_PROGRESS_HINTS_H

#include "constants/flags.h"

struct ProgressHintStep
{
    bool8 (*isComplete)(void);
    const u8 *hint;
};

static bool8 ProgressHint_Complete_SetClock(void)
{
    return FlagGet(FLAG_SET_WALL_CLOCK);
}

static bool8 ProgressHint_Complete_MeetBirch(void)
{
    return FlagGet(FLAG_RESCUED_BIRCH);
}

static bool8 ProgressHint_Complete_RivalRoute103(void)
{
    return FlagGet(FLAG_DEFEATED_RIVAL_ROUTE103);
}

static bool8 ProgressHint_Complete_RunningShoes(void)
{
    return FlagGet(FLAG_RECEIVED_RUNNING_SHOES);
}

static bool8 ProgressHint_Complete_StoneBadge(void)
{
    return FlagGet(FLAG_BADGE01_GET);
}

static bool8 ProgressHint_Complete_RecoveredDevonGoods(void)
{
    return FlagGet(FLAG_RECOVERED_DEVON_GOODS);
}

static bool8 ProgressHint_Complete_DeliverDevonGoods(void)
{
    return FlagGet(FLAG_DELIVERED_DEVON_GOODS);
}

static bool8 ProgressHint_Complete_KnuckleBadge(void)
{
    return FlagGet(FLAG_BADGE02_GET);
}

static bool8 ProgressHint_Complete_DynamoBadge(void)
{
    return FlagGet(FLAG_BADGE03_GET);
}

static bool8 ProgressHint_Complete_DeliverLetter(void)
{
    return FlagGet(FLAG_DELIVERED_STEVEN_LETTER);
}

static bool8 ProgressHint_Complete_HeatBadge(void)
{
    return FlagGet(FLAG_BADGE04_GET);
}

static bool8 ProgressHint_Complete_BalanceBadge(void)
{
    return FlagGet(FLAG_BADGE05_GET);
}

static bool8 ProgressHint_Complete_FeatherBadge(void)
{
    return FlagGet(FLAG_BADGE06_GET);
}

static bool8 ProgressHint_Complete_MindBadge(void)
{
    return FlagGet(FLAG_BADGE07_GET);
}

static bool8 ProgressHint_Complete_RainBadge(void)
{
    return FlagGet(FLAG_BADGE08_GET);
}

static bool8 ProgressHint_Complete_EliteFour(void)
{
    return FlagGet(FLAG_SYS_GAME_CLEAR);
}

// ---------------------------------------------------------------------------

static const u8 sProgressHint_SetClock[] = _(
    "Go upstairs and set the clock\n"
    "in your room.");

static const u8 sProgressHint_MeetBirch[] = _(
    "Visit PROF. BIRCH next door and\n"
    "introduce yourself.");

static const u8 sProgressHint_RivalRoute103[] = _(
    "Head onto ROUTE 103 and battle\n"
    "your rival.");

static const u8 sProgressHint_RunningShoes[] = _(
    "Return to LITTLEROOT and talk\n"
    "to MOM for RUNNING SHOES.");

static const u8 sProgressHint_StoneBadge[] = _(
    "Train up and challenge the\n"
    "RUSTBORO CITY GYM.");

static const u8 sProgressHint_DevonGoodsStolen[] = _(
    "Head toward ROUTE 116 and help\n"
    "recover the stolen DEVON GOODS.");

static const u8 sProgressHint_Slateport[] = _(
    "Check out SLATEPORT CITY and\n"
    "deliver the DEVON GOODS.");

static const u8 sProgressHint_KnuckleBadge[] = _(
    "Cross the sea to DEWFORD TOWN\n"
    "and earn the KNUCKLE BADGE.");

static const u8 sProgressHint_DynamoBadge[] = _(
    "Explore MAUVILLE CITY and take\n"
    "on WATTSON's GYM.");

static const u8 sProgressHint_DeliverLetter[] = _(
    "Deliver STEVEN's letter and find\n"
    "him in GRANITE CAVE.");

static const u8 sProgressHint_HeatBadge[] = _(
    "Visit FALLARBOR and challenge\n"
    "FLANNERY in LAVARIDGE GYM.");

static const u8 sProgressHint_BalanceBadge[] = _(
    "Head to PETALBURG and win NORMAN's\n"
    "GYM challenge.");

static const u8 sProgressHint_FeatherBadge[] = _(
    "Brave the sky routes to FORTREE\n"
    "and earn the FEATHER BADGE.");

static const u8 sProgressHint_MindBadge[] = _(
    "Sail to MOSSDEEP and defeat\n"
    "TATE & LIZA at their GYM.");

static const u8 sProgressHint_RainBadge[] = _(
    "Solve SOOTOPOLIS and challenge\n"
    "WALLACE for the RAIN BADGE.");

static const u8 sProgressHint_EliteFour[] = _(
    "You're ready! Enter the POKéMON\n"
    "LEAGUE and beat the ELITE FOUR.");

static const u8 sProgressHint_PostGame[] = _(
    "Explore HOENN, fill your DEX, and\n"
    "seek out remaining challenges!");

static const struct ProgressHintStep sProgressHints[] =
{
    { ProgressHint_Complete_SetClock,       sProgressHint_SetClock },
    { ProgressHint_Complete_MeetBirch,        sProgressHint_MeetBirch },
    { ProgressHint_Complete_RivalRoute103,    sProgressHint_RivalRoute103 },
    { ProgressHint_Complete_RunningShoes,     sProgressHint_RunningShoes },
    { ProgressHint_Complete_StoneBadge,          sProgressHint_StoneBadge },
    { ProgressHint_Complete_RecoveredDevonGoods, sProgressHint_DevonGoodsStolen },
    { ProgressHint_Complete_DeliverDevonGoods,   sProgressHint_Slateport },
    { ProgressHint_Complete_KnuckleBadge,        sProgressHint_KnuckleBadge },
    { ProgressHint_Complete_DynamoBadge,      sProgressHint_DynamoBadge },
    { ProgressHint_Complete_DeliverLetter,    sProgressHint_DeliverLetter },
    { ProgressHint_Complete_HeatBadge,        sProgressHint_HeatBadge },
    { ProgressHint_Complete_BalanceBadge,     sProgressHint_BalanceBadge },
    { ProgressHint_Complete_FeatherBadge,     sProgressHint_FeatherBadge },
    { ProgressHint_Complete_MindBadge,        sProgressHint_MindBadge },
    { ProgressHint_Complete_RainBadge,        sProgressHint_RainBadge },
    { ProgressHint_Complete_EliteFour,        sProgressHint_EliteFour },
};

#endif // GUARD_DATA_PROGRESS_HINTS_H
