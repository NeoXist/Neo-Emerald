#include "global.h"
#include "event_data.h"
#include "fossil_pool.h"
#include "constants/flags.h"
#include "constants/fossil_pool.h"
#include "constants/items.h"
#include "constants/vars.h"

static const u16 sFossilPoolItems[FOSSIL_POOL_COUNT] =
{
    [0] = ITEM_ROOT_FOSSIL,
    [1] = ITEM_CLAW_FOSSIL,
    [2] = ITEM_SKULL_FOSSIL,
    [3] = ITEM_ARMOR_FOSSIL,
    [4] = ITEM_COVER_FOSSIL,
    [5] = ITEM_PLUME_FOSSIL,
    [6] = ITEM_JAW_FOSSIL,
    [7] = ITEM_SAIL_FOSSIL,
};

static u16 GetFossilPoolTakenMask(void)
{
    return VarGet(VAR_FOSSIL_POOL_TAKEN_MASK);
}

static void SetFossilPoolTakenMask(u16 mask)
{
    VarSet(VAR_FOSSIL_POOL_TAKEN_MASK, mask);
}

static u8 sPendingFossilIndex;

u16 IsFossilPoolEmpty(void)
{
    return GetFossilPoolTakenMask() == (FOSSIL_POOL_BIT_ROOT | FOSSIL_POOL_BIT_CLAW
        | FOSSIL_POOL_BIT_SKULL | FOSSIL_POOL_BIT_ARMOR | FOSSIL_POOL_BIT_COVER
        | FOSSIL_POOL_BIT_PLUME | FOSSIL_POOL_BIT_JAW | FOSSIL_POOL_BIT_SAIL);
}

static bool32 HasTakenFossilFromLocation(u8 location)
{
    if (location == FOSSIL_POOL_LOCATION_DESERT_UNDERPASS)
        return FlagGet(FLAG_GOT_FOSSIL_FROM_DESERT_UNDERPASS);

    if (location == FOSSIL_POOL_LOCATION_MIRAGE_TOWER)
        return FlagGet(FLAG_GOT_FOSSIL_FROM_MIRAGE_TOWER);

    return TRUE;
}

u16 TryTakeRandomFossilFromPool(void)
{
    u16 taken = GetFossilPoolTakenMask();
    u8 remainingIndices[FOSSIL_POOL_COUNT];
    u8 i;
    u8 count = 0;
    u8 pick;

    if (gSpecialVar_0x8008 >= FOSSIL_POOL_LOCATION_MIRAGE_TOWER + 1)
        return FALSE;

    if (HasTakenFossilFromLocation(gSpecialVar_0x8008))
        return FALSE;

    for (i = 0; i < FOSSIL_POOL_COUNT; i++)
    {
        if (!(taken & (1 << i)))
            remainingIndices[count++] = i;
    }

    if (count == 0)
        return FALSE;

    pick = remainingIndices[Random() % count];
    sPendingFossilIndex = pick;
    gSpecialVar_0x8004 = sFossilPoolItems[pick];
    return TRUE;
}

u16 ConfirmFossilPoolTake(void)
{
    u16 taken = GetFossilPoolTakenMask();

    SetFossilPoolTakenMask(taken | (1 << sPendingFossilIndex));

    if (gSpecialVar_0x8008 == FOSSIL_POOL_LOCATION_DESERT_UNDERPASS)
        FlagSet(FLAG_GOT_FOSSIL_FROM_DESERT_UNDERPASS);
    else if (gSpecialVar_0x8008 == FOSSIL_POOL_LOCATION_MIRAGE_TOWER)
        FlagSet(FLAG_GOT_FOSSIL_FROM_MIRAGE_TOWER);

    return TRUE;
}

void FossilPool_UpdateVisibility(void)
{
    if (VarGet(VAR_MIRAGE_TOWER_STATE) < 2
        || FlagGet(FLAG_GOT_FOSSIL_FROM_DESERT_UNDERPASS))
        FlagSet(FLAG_HIDE_DESERT_UNDERPASS_FOSSIL);
    else
        FlagClear(FLAG_HIDE_DESERT_UNDERPASS_FOSSIL);

    if (FlagGet(FLAG_GOT_FOSSIL_FROM_MIRAGE_TOWER))
    {
        FlagSet(FLAG_HIDE_MIRAGE_TOWER_ROOT_FOSSIL);
        FlagSet(FLAG_HIDE_MIRAGE_TOWER_CLAW_FOSSIL);
    }
    else
    {
        FlagClear(FLAG_HIDE_MIRAGE_TOWER_ROOT_FOSSIL);
        FlagSet(FLAG_HIDE_MIRAGE_TOWER_CLAW_FOSSIL);
    }
}
