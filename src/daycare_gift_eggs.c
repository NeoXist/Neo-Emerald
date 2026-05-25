#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "constants/daycare_gift_eggs.h"
#include "constants/pokemon.h"
#include "constants/species.h"

// Mystery egg pool (~36 slots). One entry per species.
// Deerling / Minior: list any one form (or SPECIES_DEERLING / SPECIES_MINIOR_CORE);
// a random form is rolled when that slot wins. Edit forms in the arrays below.
static const u16 sDaycareGiftPoolSpecies[] =
{
    SPECIES_SEVIPER,    SPECIES_ZANGOOSE,   SPECIES_MARACTUS,   SPECIES_AUDINO,     SPECIES_ROTOM,
    SPECIES_SABLEYE,    SPECIES_MAWILE,     SPECIES_PINSIR,     SPECIES_HERACROSS,  SPECIES_DRAMPA,
    SPECIES_HEATMOR,    SPECIES_BUNEARY,    SPECIES_SWABLU,     SPECIES_MEDITITE,   SPECIES_GIRAFARIG,
    SPECIES_BLITZLE,    SPECIES_SNOM,       SPECIES_WIMPOD,     SPECIES_LARVESTA,   SPECIES_EKANS,
    SPECIES_INKAY,      SPECIES_MISDREAVUS, SPECIES_ROOKIDEE,   SPECIES_ARON,       SPECIES_PAWNIARD,
    SPECIES_SANDILE,    SPECIES_SHINX,      SPECIES_TRAPINCH,   SPECIES_GLIMMET,    SPECIES_SALANDIT,
    SPECIES_MIENFOO,    SPECIES_CLAMPERL,   SPECIES_SNOVER,     SPECIES_RALTS,      SPECIES_DEERLING,
    SPECIES_MINIOR_CORE,
};

static const u16 sDaycareGiftDeerlingForms[] =
{
    SPECIES_DEERLING_SPRING,
    SPECIES_DEERLING_SUMMER,
    SPECIES_DEERLING_AUTUMN,
    SPECIES_DEERLING_WINTER,
};

static const u16 sDaycareGiftMiniorCoreForms[] =
{
    SPECIES_MINIOR_CORE_RED,
    SPECIES_MINIOR_CORE_ORANGE,
    SPECIES_MINIOR_CORE_YELLOW,
    SPECIES_MINIOR_CORE_GREEN,
    SPECIES_MINIOR_CORE_BLUE,
    SPECIES_MINIOR_CORE_INDIGO,
    SPECIES_MINIOR_CORE_VIOLET,
};

// All 15 main-line starters (edit if your ROM uses a different set).
static const u16 sDaycareGiftStarterSpecies[] =
{
    SPECIES_TREECKO,    SPECIES_TORCHIC,   SPECIES_MUDKIP,
    SPECIES_SPRIGATITO, SPECIES_FENNEKIN,  SPECIES_POPPLIO,
    SPECIES_CHIKORITA,  SPECIES_CYNDAQUIL, SPECIES_TOTODILE,
    SPECIES_TURTWIG,    SPECIES_CHIMCHAR,  SPECIES_PIPLUP,
    SPECIES_SNIVY,      SPECIES_TEPIG,     SPECIES_OSHAWOTT,
};

static u16 RandomSpeciesFromPool(const u16 *pool, u32 count)
{
    return pool[Random() % count];
}

static bool32 IsDaycareGiftDeerlingSpecies(u16 species)
{
    switch (species)
    {
    case SPECIES_DEERLING:
    case SPECIES_DEERLING_SPRING:
    case SPECIES_DEERLING_SUMMER:
    case SPECIES_DEERLING_AUTUMN:
    case SPECIES_DEERLING_WINTER:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool32 IsDaycareGiftMiniorSpecies(u16 species)
{
    switch (species)
    {
    case SPECIES_MINIOR:
    case SPECIES_MINIOR_METEOR:
    case SPECIES_MINIOR_CORE:
    case SPECIES_MINIOR_METEOR_RED:
    case SPECIES_MINIOR_METEOR_ORANGE:
    case SPECIES_MINIOR_METEOR_YELLOW:
    case SPECIES_MINIOR_METEOR_GREEN:
    case SPECIES_MINIOR_METEOR_BLUE:
    case SPECIES_MINIOR_METEOR_INDIGO:
    case SPECIES_MINIOR_METEOR_VIOLET:
    case SPECIES_MINIOR_CORE_RED:
    case SPECIES_MINIOR_CORE_ORANGE:
    case SPECIES_MINIOR_CORE_YELLOW:
    case SPECIES_MINIOR_CORE_GREEN:
    case SPECIES_MINIOR_CORE_BLUE:
    case SPECIES_MINIOR_CORE_INDIGO:
    case SPECIES_MINIOR_CORE_VIOLET:
        return TRUE;
    default:
        return FALSE;
    }
}

static u16 ResolveDaycareGiftPoolSpecies(u16 species)
{
    if (IsDaycareGiftDeerlingSpecies(species))
        return sDaycareGiftDeerlingForms[Random() % ARRAY_COUNT(sDaycareGiftDeerlingForms)];

    if (IsDaycareGiftMiniorSpecies(species))
        return sDaycareGiftMiniorCoreForms[Random() % ARRAY_COUNT(sDaycareGiftMiniorCoreForms)];

    return species;
}

static u16 TryGiveGiftEgg(u16 species)
{
    u8 result = ScriptGiveEgg(species);

    gSpecialVar_0x8004 = species;

    if (result == MON_CANT_GIVE)
        return DAYCARE_GIFT_EGG_NO_ROOM;

    return DAYCARE_GIFT_EGG_SUCCESS;
}

u16 GetDaycareGiftPoolEggsRemaining(void)
{
    u16 count = VarGet(VAR_DAYCARE_GIFT_POOL_EGG_COUNT);

    if (count >= DAYCARE_GIFT_POOL_EGG_MAX)
        return 0;

    return DAYCARE_GIFT_POOL_EGG_MAX - count;
}

u16 GiveDaycareGiftPoolEgg(void)
{
    u16 count = VarGet(VAR_DAYCARE_GIFT_POOL_EGG_COUNT);
    u16 species;
    u16 result;

    if (count >= DAYCARE_GIFT_POOL_EGG_MAX)
        return DAYCARE_GIFT_EGG_MAX_REACHED;

    species = RandomSpeciesFromPool(sDaycareGiftPoolSpecies, ARRAY_COUNT(sDaycareGiftPoolSpecies));
    species = ResolveDaycareGiftPoolSpecies(species);
    result = TryGiveGiftEgg(species);

    if (result == DAYCARE_GIFT_EGG_SUCCESS)
        VarSet(VAR_DAYCARE_GIFT_POOL_EGG_COUNT, count + 1);

    return result;
}

u16 GiveDaycareGiftStarterEgg(void)
{
    u16 species;
    u16 result;

    if (FlagGet(FLAG_DAYCARE_GIFT_STARTER_EGG_RECEIVED))
        return DAYCARE_GIFT_EGG_ALREADY_RECEIVED;

    species = RandomSpeciesFromPool(sDaycareGiftStarterSpecies, ARRAY_COUNT(sDaycareGiftStarterSpecies));
    result = TryGiveGiftEgg(species);

    if (result == DAYCARE_GIFT_EGG_SUCCESS)
        FlagSet(FLAG_DAYCARE_GIFT_STARTER_EGG_RECEIVED);

    return result;
}
