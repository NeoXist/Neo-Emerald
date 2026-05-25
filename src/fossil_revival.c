#include "global.h"
#include "event_data.h"
#include "fossil_revival.h"
#include "item.h"
#include "constants/fossil_revival.h"
#include "constants/items.h"
#include "constants/species.h"
#include "constants/vars.h"

struct FossilRevivalEntry
{
    u16 item;
    u16 species;
};

static const struct FossilRevivalEntry sFossilRevivalEntries[FOSSIL_REVIVAL_COUNT] =
{
    [FOSSIL_REVIVAL_ROOT]  = { ITEM_ROOT_FOSSIL,  SPECIES_LILEEP   },
    [FOSSIL_REVIVAL_CLAW]  = { ITEM_CLAW_FOSSIL,  SPECIES_ANORITH  },
    [FOSSIL_REVIVAL_SKULL] = { ITEM_SKULL_FOSSIL, SPECIES_CRANIDOS },
    [FOSSIL_REVIVAL_ARMOR] = { ITEM_ARMOR_FOSSIL, SPECIES_SHIELDON },
    [FOSSIL_REVIVAL_COVER] = { ITEM_COVER_FOSSIL, SPECIES_TIRTOUGA },
    [FOSSIL_REVIVAL_PLUME] = { ITEM_PLUME_FOSSIL, SPECIES_ARCHEN   },
    [FOSSIL_REVIVAL_JAW]   = { ITEM_JAW_FOSSIL,   SPECIES_TYRUNT   },
    [FOSSIL_REVIVAL_SAIL]  = { ITEM_SAIL_FOSSIL,  SPECIES_AMAURA   },
};

struct FossilRevivalLocationData
{
    u16 stateVar;
    u16 whichVar;
};

static const struct FossilRevivalLocationData sFossilRevivalLocations[FOSSIL_REVIVAL_LOCATION_COUNT] =
{
    [FOSSIL_REVIVAL_DEVON] =
    {
        .stateVar = VAR_FOSSIL_RESURRECTION_STATE,
        .whichVar = VAR_WHICH_FOSSIL_REVIVED,
    },
    [FOSSIL_REVIVAL_SLATEPORT] =
    {
        .stateVar = VAR_SLATEPORT_FOSSIL_RESURRECTION_STATE,
        .whichVar = VAR_SLATEPORT_WHICH_FOSSIL_REVIVED,
    },
};

static const struct FossilRevivalLocationData *GetLocationData(void)
{
    if (gSpecialVar_0x8008 >= FOSSIL_REVIVAL_LOCATION_COUNT)
        return NULL;

    return &sFossilRevivalLocations[gSpecialVar_0x8008];
}

static u8 GetState(const struct FossilRevivalLocationData *location)
{
    return VarGet(location->stateVar);
}

static void SetState(const struct FossilRevivalLocationData *location, u8 state)
{
    VarSet(location->stateVar, state);
}

static u8 GetWhichFossil(const struct FossilRevivalLocationData *location)
{
    return VarGet(location->whichVar);
}

static void SetWhichFossil(const struct FossilRevivalLocationData *location, u8 index)
{
    VarSet(location->whichVar, index);
}

u16 FossilRevival_AdvanceReadyIfRegenerating(void)
{
    const struct FossilRevivalLocationData *location = GetLocationData();

    if (location == NULL)
        return FALSE;

    if (GetState(location) == FOSSIL_REVIVAL_STATE_REGENERATING)
        SetState(location, FOSSIL_REVIVAL_STATE_READY);

    return TRUE;
}

u16 FossilRevival_GetState(void)
{
    const struct FossilRevivalLocationData *location = GetLocationData();

    if (location == NULL)
        return FOSSIL_REVIVAL_STATE_IDLE;

    return GetState(location);
}

u16 FossilRevival_HasAnyFossilInBag(void)
{
    u8 i;

    for (i = 0; i < FOSSIL_REVIVAL_COUNT; i++)
    {
        if (CheckBagHasItem(sFossilRevivalEntries[i].item, 1))
            return TRUE;
    }

    return FALSE;
}

u16 FossilRevival_CountFossilsInBag(void)
{
    u8 i;
    u8 count = 0;

    for (i = 0; i < FOSSIL_REVIVAL_COUNT; i++)
    {
        if (CheckBagHasItem(sFossilRevivalEntries[i].item, 1))
            count++;
    }

    return count;
}

u16 FossilRevival_GetOnlyFossilIndex(void)
{
    u8 i;
    u8 foundIndex = FOSSIL_REVIVAL_COUNT;
    u8 count = 0;

    for (i = 0; i < FOSSIL_REVIVAL_COUNT; i++)
    {
        if (CheckBagHasItem(sFossilRevivalEntries[i].item, 1))
        {
            foundIndex = i;
            count++;
        }
    }

    if (count != 1)
        return FOSSIL_REVIVAL_COUNT;

    return foundIndex;
}

u16 FossilRevival_SubmitSelectedFossil(void)
{
    const struct FossilRevivalLocationData *location = GetLocationData();
    u8 index = VarGet(VAR_RESULT);

    if (location == NULL || index >= FOSSIL_REVIVAL_COUNT)
        return FALSE;

    if (!CheckBagHasItem(sFossilRevivalEntries[index].item, 1))
        return FALSE;

    RemoveBagItem(sFossilRevivalEntries[index].item, 1);
    SetWhichFossil(location, index);
    SetState(location, FOSSIL_REVIVAL_STATE_REGENERATING);
    gSpecialVar_0x8004 = sFossilRevivalEntries[index].item;
    return TRUE;
}

u16 FossilRevival_GetPendingSpecies(void)
{
    const struct FossilRevivalLocationData *location = GetLocationData();
    u8 index;

    if (location == NULL)
        return SPECIES_NONE;

    index = GetWhichFossil(location);
    if (index >= FOSSIL_REVIVAL_COUNT)
        return SPECIES_NONE;

    return sFossilRevivalEntries[index].species;
}

u16 FossilRevival_FinishRevival(void)
{
    const struct FossilRevivalLocationData *location = GetLocationData();

    if (location == NULL)
        return FALSE;

    SetState(location, FOSSIL_REVIVAL_STATE_IDLE);
    return TRUE;
}
