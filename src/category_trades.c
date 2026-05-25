#include "global.h"
#include "category_trades.h"
#include "data.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "string_util.h"
#include "constants/category_trades.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "constants/types.h"

bool8 gCategoryTradeSceneActive = FALSE;

enum CategoryTradeRequirement
{
    CAT_TRADE_REQ_EGG_GROUP,
    CAT_TRADE_REQ_TYPE,
    CAT_TRADE_REQ_SPECIES,
    CAT_TRADE_REQ_SPECIES_GENDER,
    CAT_TRADE_REQ_WATER_EGG_GROUP,
};

enum CategoryTradeIvMode
{
    CAT_TRADE_IV_RANDOM,
    CAT_TRADE_IV_MAX,
};

struct CategoryTrade
{
    u8 requirement;
    u8 requirementParam;
    u16 requiredSpecies;
    u8 requiredGender; // MON_MALE, MON_FEMALE, or 0xFF for any

    u16 rewardSpecies;
    u8 rewardGender; // MON_MALE, MON_FEMALE, or MON_GENDER_RANDOM
    u8 nature;       // NATURE_* or NATURE_RANDOM
    u8 ivMode;
    const u8 nickname[POKEMON_NAME_LENGTH + 1];
    const u8 *offerDescription;
};

static const u8 sCategoryTradeOtName[] = _("Patron");

static const u8 sText_OfferFieldEgg[] = _("a FIELD egg group POKéMON");
static const u8 sText_OfferFemaleRalts[] = _("a female RALTS");
static const u8 sText_OfferMaleCombee[] = _("a male COMBEE");
static const u8 sText_OfferFireType[] = _("a Fire-type POKéMON");
static const u8 sText_OfferMineralEgg[] = _("a MINERAL egg group POKéMON");
static const u8 sText_OfferVulpix[] = _("a VULPIX");
static const u8 sText_OfferFlyingType[] = _("a Flying-type POKéMON");
static const u8 sText_OfferFightingType[] = _("a Fighting-type POKéMON");
static const u8 sText_OfferFairyType[] = _("a Fairy-type POKéMON");
static const u8 sText_OfferWaterEgg[] = _("a WATER 1, 2, or 3 egg group POKéMON");
static const u8 sText_OfferDragonType[] = _("a Dragon-type POKéMON");
static const u8 sText_OfferAmorphousEgg[] = _("an AMORPHOUS egg group POKéMON");

static const struct CategoryTrade sCategoryTrades[] =
{
    [CATEGORY_TRADE_FIELD_POOCHYENA] =
    {
        .requirement = CAT_TRADE_REQ_EGG_GROUP,
        .requirementParam = EGG_GROUP_FIELD,
        .rewardSpecies = SPECIES_POOCHYENA,
        .rewardGender = MON_GENDER_FEMALE,
        .nature = NATURE_JOLLY,
        .ivMode = CAT_TRADE_IV_MAX,
        .nickname = _("Nyx"),
        .offerDescription = sText_OfferFieldEgg,
    },
    [CATEGORY_TRADE_FEMALE_RALTS_MALE_RALTS] =
    {
        .requirement = CAT_TRADE_REQ_SPECIES_GENDER,
        .requiredSpecies = SPECIES_RALTS,
        .requiredGender = MON_FEMALE,
        .rewardSpecies = SPECIES_RALTS,
        .rewardGender = MON_MALE,
        .nature = NATURE_ADAMANT,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Apollo"),
        .offerDescription = sText_OfferFemaleRalts,
    },
    [CATEGORY_TRADE_MALE_COMBEE_FEMALE_COMBEE] =
    {
        .requirement = CAT_TRADE_REQ_SPECIES_GENDER,
        .requiredSpecies = SPECIES_COMBEE,
        .requiredGender = MON_MALE,
        .rewardSpecies = SPECIES_COMBEE,
        .rewardGender = MON_FEMALE,
        .nature = NATURE_MODEST,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Hera"),
        .offerDescription = sText_OfferMaleCombee,
    },
    [CATEGORY_TRADE_FIRE_SNEASEL] =
    {
        .requirement = CAT_TRADE_REQ_TYPE,
        .requirementParam = TYPE_FIRE,
        .rewardSpecies = SPECIES_SNEASEL,
        .rewardGender = MON_GENDER_MALE,
        .nature = NATURE_ADAMANT,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Hermes"),
        .offerDescription = sText_OfferFireType,
    },
    [CATEGORY_TRADE_MINERAL_HONEDGE] =
    {
        .requirement = CAT_TRADE_REQ_EGG_GROUP,
        .requirementParam = EGG_GROUP_MINERAL,
        .rewardSpecies = SPECIES_HONEDGE,
        .rewardGender = MON_GENDER_FEMALE,
        .nature = NATURE_ADAMANT,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Athena"),
        .offerDescription = sText_OfferMineralEgg,
    },
    [CATEGORY_TRADE_VULPIX_ALOLAN_VULPIX] =
    {
        .requirement = CAT_TRADE_REQ_SPECIES,
        .requiredSpecies = SPECIES_VULPIX,
        .rewardSpecies = SPECIES_VULPIX_ALOLA,
        .rewardGender = MON_GENDER_FEMALE,
        .nature = NATURE_MODEST,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Hestia"),
        .offerDescription = sText_OfferVulpix,
    },
    [CATEGORY_TRADE_FLYING_HAWLUCHA] =
    {
        .requirement = CAT_TRADE_REQ_TYPE,
        .requirementParam = TYPE_FLYING,
        .rewardSpecies = SPECIES_HAWLUCHA,
        .rewardGender = MON_GENDER_MALE,
        .nature = NATURE_ADAMANT,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Heracles"),
        .offerDescription = sText_OfferFlyingType,
    },
    [CATEGORY_TRADE_FIGHTING_ELECTRIKE] =
    {
        .requirement = CAT_TRADE_REQ_TYPE,
        .requirementParam = TYPE_FIGHTING,
        .rewardSpecies = SPECIES_ELECTRIKE,
        .rewardGender = MON_GENDER_MALE,
        .nature = NATURE_TIMID,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Zeus"),
        .offerDescription = sText_OfferFightingType,
    },
    [CATEGORY_TRADE_FAIRY_ROTOM] =
    {
        .requirement = CAT_TRADE_REQ_TYPE,
        .requirementParam = TYPE_FAIRY,
        .rewardSpecies = SPECIES_ROTOM,
        .rewardGender = MON_GENDER_UNKNOWN,
        .nature = NATURE_MODEST,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Hephaestus"),
        .offerDescription = sText_OfferFairyType,
    },
    [CATEGORY_TRADE_WATER_EGG_FEEBAS] =
    {
        .requirement = CAT_TRADE_REQ_WATER_EGG_GROUP,
        .rewardSpecies = SPECIES_FEEBAS,
        .rewardGender = MON_GENDER_FEMALE,
        .nature = NATURE_MODEST,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Aphrodite"),
        .offerDescription = sText_OfferWaterEgg,
    },
    [CATEGORY_TRADE_DRAGON_AXEW] =
    {
        .requirement = CAT_TRADE_REQ_TYPE,
        .requirementParam = TYPE_DRAGON,
        .rewardSpecies = SPECIES_AXEW,
        .rewardGender = MON_GENDER_MALE,
        .nature = NATURE_JOLLY,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Ares"),
        .offerDescription = sText_OfferDragonType,
    },
    [CATEGORY_TRADE_AMORPHOUS_LITWICK] =
    {
        .requirement = CAT_TRADE_REQ_EGG_GROUP,
        .requirementParam = EGG_GROUP_AMORPHOUS,
        .rewardSpecies = SPECIES_LITWICK,
        .rewardGender = MON_GENDER_MALE,
        .nature = NATURE_TIMID,
        .ivMode = CAT_TRADE_IV_RANDOM,
        .nickname = _("Hades"),
        .offerDescription = sText_OfferAmorphousEgg,
    },
};

static bool32 SpeciesInEggGroup(u16 species, u8 eggGroup)
{
    if (eggGroup == EGG_GROUP_NONE)
        return FALSE;

    return gSpeciesInfo[species].eggGroups[0] == eggGroup
        || gSpeciesInfo[species].eggGroups[1] == eggGroup;
}

static bool32 SpeciesInWaterEggGroup(u16 species)
{
    return SpeciesInEggGroup(species, EGG_GROUP_WATER_1)
        || SpeciesInEggGroup(species, EGG_GROUP_WATER_2)
        || SpeciesInEggGroup(species, EGG_GROUP_WATER_3);
}

static bool32 BoxMonMeetsRequirement(struct BoxPokemon *boxMon, const struct CategoryTrade *trade)
{
    u16 species;
    u8 gender;

    if (GetBoxMonData(boxMon, MON_DATA_IS_EGG))
        return FALSE;

    species = GetBoxMonData(boxMon, MON_DATA_SPECIES);
    if (species == SPECIES_NONE || species == SPECIES_EGG)
        return FALSE;

    switch (trade->requirement)
    {
    case CAT_TRADE_REQ_EGG_GROUP:
        return SpeciesInEggGroup(species, trade->requirementParam);
    case CAT_TRADE_REQ_TYPE:
        return IsSpeciesOfType(species, trade->requirementParam);
    case CAT_TRADE_REQ_SPECIES:
        return species == trade->requiredSpecies;
    case CAT_TRADE_REQ_SPECIES_GENDER:
        if (species != trade->requiredSpecies)
            return FALSE;
        gender = GetBoxMonGender(boxMon);
        return gender == trade->requiredGender;
    case CAT_TRADE_REQ_WATER_EGG_GROUP:
        return SpeciesInWaterEggGroup(species);
    default:
        return FALSE;
    }
}

static u8 GetRewardGender(const struct CategoryTrade *trade)
{
    if (trade->rewardGender == MON_GENDER_RANDOM)
        return MON_GENDER_RANDOM;

    return trade->rewardGender;
}

static void SetMonIvs(struct Pokemon *mon, u8 ivMode)
{
    u32 i;
    u8 iv;

    for (i = 0; i < NUM_STATS; i++)
    {
        if (ivMode == CAT_TRADE_IV_MAX)
            iv = MAX_PER_STAT_IVS;
        else
            iv = Random() % (MAX_PER_STAT_IVS + 1);

        SetMonData(mon, MON_DATA_HP_IV + i, &iv);
    }
}

static void SetMonHiddenAbility(struct Pokemon *mon)
{
    u16 species = GetMonData(mon, MON_DATA_SPECIES);
    u8 abilityNum = NUM_NORMAL_ABILITY_SLOTS;

    if (GetAbilityBySpecies(species, abilityNum) == ABILITY_NONE)
    {
        for (abilityNum = 0; abilityNum < NUM_ABILITY_SLOTS; abilityNum++)
        {
            if (GetAbilityBySpecies(species, abilityNum) != ABILITY_NONE)
                break;
        }
    }

    SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
}

u16 BufferCategoryTradeInfo(void)
{
    const struct CategoryTrade *trade;

    if (gSpecialVar_0x8008 >= CATEGORY_TRADE_COUNT)
        return FALSE;

    trade = &sCategoryTrades[gSpecialVar_0x8008];
    StringCopy(gStringVar1, trade->offerDescription);
    StringCopy(gStringVar2, GetSpeciesName(trade->rewardSpecies));
    StringCopy(gStringVar3, trade->nickname);
    return TRUE;
}

u16 CheckCategoryTradeOffer(void)
{
    struct BoxPokemon *boxMon;
    const struct CategoryTrade *trade;

    if (gSpecialVar_0x8008 >= CATEGORY_TRADE_COUNT)
        return FALSE;

    trade = &sCategoryTrades[gSpecialVar_0x8008];
    boxMon = GetSelectedBoxMonFromPcOrParty();

    if (BoxMonMeetsRequirement(boxMon, trade))
        return TRUE;

    return FALSE;
}

void CreateCategoryTradePokemon(void)
{
    const struct CategoryTrade *trade;
    struct BoxPokemon *offeredBoxMon;
    struct Pokemon *pokemon = &gEnemyParty[0];
    u8 level;
    u8 gender;
    u32 personality;
    u8 language;
    metloc_u8_t metLocation = METLOC_IN_GAME_TRADE;

    if (gSpecialVar_0x8008 >= CATEGORY_TRADE_COUNT)
        return;

    trade = &sCategoryTrades[gSpecialVar_0x8008];
    offeredBoxMon = GetSelectedBoxMonFromPcOrParty();
    level = GetLevelFromBoxMonExp(offeredBoxMon);
    gender = GetRewardGender(trade);
    personality = GetMonPersonality(trade->rewardSpecies, gender, trade->nature, RANDOM_UNOWN_LETTER);

    CreateMon(pokemon, trade->rewardSpecies, level, personality, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(pokemon);

    SetMonIvs(pokemon, trade->ivMode);
    SetMonHiddenAbility(pokemon);
    SetMonData(pokemon, MON_DATA_NICKNAME, trade->nickname);
    SetMonData(pokemon, MON_DATA_OT_NAME, sCategoryTradeOtName);
    SetMonData(pokemon, MON_DATA_MET_LOCATION, &metLocation);
    language = GAME_LANGUAGE;
    SetMonData(pokemon, MON_DATA_LANGUAGE, &language);

    if (trade->rewardGender != MON_GENDER_RANDOM)
        SetMonData(pokemon, MON_DATA_GENDER, &trade->rewardGender);

    CalculateMonStats(pokemon);
    gCategoryTradeSceneActive = TRUE;
}
