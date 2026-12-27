// Changelog data for the Game Documents key item.
// Add new entries here whenever you change abilities, moves, or Pokémon.

#ifndef GUARD_DATA_GAME_DOCUMENTS_ENTRIES_H
#define GUARD_DATA_GAME_DOCUMENTS_ENTRIES_H

enum GameDocumentsCategory
{
    GAME_DOCS_CAT_ABILITIES,
    GAME_DOCS_CAT_MOVES,
    GAME_DOCS_CAT_POKEMON_NEW,
    GAME_DOCS_CAT_POKEMON_CHANGES,
    GAME_DOCS_CAT_FEATURES,
    GAME_DOCS_CAT_SEARCH,
    GAME_DOCS_CAT_COUNT
};

struct GameDocumentsEntry
{
    const u8 *title;
    const u8 *description;
};

struct GameDocumentsCategoryInfo
{
    const u8 *name;
    const struct GameDocumentsEntry *entries;
    u16 count;
};

// ---------------------------------------------------------------------------
// Abilities
// ---------------------------------------------------------------------------

static const u8 sGameDocs_Ability_Songbird_Title[] = _("Songbird");
static const u8 sGameDocs_Ability_Songbird_Desc[] = _(
    "NEW ABILITY\n"
    "\n"
    "When the Pokémon uses a\n"
    "sound-based move, its\n"
    "Special Attack rises.");

static const u8 sGameDocs_Ability_Tempest_Title[] = _("Tempest");
static const u8 sGameDocs_Ability_Tempest_Desc[] = _(
    "NEW ABILITY\n"
    "\n"
    "Summons rain when the\n"
    "Pokémon enters battle.\n"
    "Boosts Flying moves.");

static const u8 sGameDocs_Ability_Resolve_Title[] = _("Resolve");
static const u8 sGameDocs_Ability_Resolve_Desc[] = _(
    "NEW ABILITY\n"
    "\n"
    "The Pokémon cannot flinch\n"
    "and takes less damage from\n"
    "supereffective moves.");

static const u8 sGameDocs_Ability_Placeholder_Title[] = _("More abilities…");
static const u8 sGameDocs_Ability_Placeholder_Desc[] = _(
    "Custom abilities such as\n"
    "Majestic, Prowess, Snow\n"
    "Force, Striker, and others\n"
    "are in this game.\n"
    "\n"
    "Edit src/data/\n"
    "game_documents_entries.h\n"
    "to document each one.");

static const struct GameDocumentsEntry sGameDocs_Abilities[] =
{
    { sGameDocs_Ability_Songbird_Title, sGameDocs_Ability_Songbird_Desc },
    { sGameDocs_Ability_Tempest_Title,  sGameDocs_Ability_Tempest_Desc },
    { sGameDocs_Ability_Resolve_Title,  sGameDocs_Ability_Resolve_Desc },
    { sGameDocs_Ability_Placeholder_Title, sGameDocs_Ability_Placeholder_Desc },
};

// ---------------------------------------------------------------------------
// Moves
// ---------------------------------------------------------------------------

static const u8 sGameDocs_Move_Placeholder_Title[] = _("Move changes");
static const u8 sGameDocs_Move_Placeholder_Desc[] = _(
    "List new and rebalanced\n"
    "moves here.\n"
    "\n"
    "Example format:\n"
    "  \"Tackle - power 40→45\"\n"
    "  \"New: Hyper Drill\"");

static const struct GameDocumentsEntry sGameDocs_Moves[] =
{
    { sGameDocs_Move_Placeholder_Title, sGameDocs_Move_Placeholder_Desc },
};

// ---------------------------------------------------------------------------
// New Pokémon
// ---------------------------------------------------------------------------

static const u8 sGameDocs_Mon_ElysianDex_Title[] = _("Elysian Pokédex");
static const u8 sGameDocs_Mon_ElysianDex_Desc[] = _(
    "The regional Pokédex lists\n"
    "494 Pokémon native to the\n"
    "Elysian region.\n"
    "\n"
    "Press SELECT in the Pokédex,\n"
    "choose MODE, then pick\n"
    "ELYSIAN DEX.");

static const u8 sGameDocs_Mon_Placeholder_Title[] = _("New species…");
static const u8 sGameDocs_Mon_Placeholder_Desc[] = _(
    "Add each new species here\n"
    "with typing, abilities, and\n"
    "where to find it.");

static const struct GameDocumentsEntry sGameDocs_PokemonNew[] =
{
    { sGameDocs_Mon_ElysianDex_Title, sGameDocs_Mon_ElysianDex_Desc },
    { sGameDocs_Mon_Placeholder_Title, sGameDocs_Mon_Placeholder_Desc },
};

// ---------------------------------------------------------------------------
// Pokémon balance changes
// ---------------------------------------------------------------------------

static const u8 sGameDocs_MonChange_Placeholder_Title[] = _("Stat & ability changes");
static const u8 sGameDocs_MonChange_Placeholder_Desc[] = _(
    "Document buffs and nerfs\n"
    "here. Example:\n"
    "\n"
    "  \"Charizard\n"
    "   Speed 100→110\n"
    "   Ability: Solar Power\"\n"
    "\n"
    "One entry per Pokémon\n"
    "keeps things easy to read.");

static const struct GameDocumentsEntry sGameDocs_PokemonChanges[] =
{
    { sGameDocs_MonChange_Placeholder_Title, sGameDocs_MonChange_Placeholder_Desc },
};

// ---------------------------------------------------------------------------
// Features & QoL
// ---------------------------------------------------------------------------

static const u8 sGameDocs_Feat_Challenge_Title[] = _("Challenge options");
static const u8 sGameDocs_Feat_Challenge_Desc[] = _(
    "Press L or R on the OPTION\n"
    "menu before your first rival\n"
    "battle to open CHALLENGE.\n"
    "\n"
    "Set difficulty, EVs, level\n"
    "caps, double EXP, gym\n"
    "gimmicks, enemy IVs, and\n"
    "more.");

static const u8 sGameDocs_Feat_RareCandyBox_Title[] = _("Rare Candy Box");
static const u8 sGameDocs_Feat_RareCandyBox_Desc[] = _(
    "On HARD difficulty, or when\n"
    "enabled in CHALLENGE, you\n"
    "receive a key item that\n"
    "never runs out of Rare\n"
    "Candies.");

static const u8 sGameDocs_Feat_GymGimmicks_Title[] = _("Gym gimmicks");
static const u8 sGameDocs_Feat_GymGimmicks_Desc[] = _(
    "Optional gym battle rules\n"
    "that change field conditions\n"
    "during leader fights.\n"
    "\n"
    "Toggle in CHALLENGE options.");

static const u8 sGameDocs_Feat_Version_Title[] = _("Elysian Emerald");
static const u8 sGameDocs_Feat_Version_Desc[] = _(
    "GAME VERSION\n"
    "\n"
    "The version number is shown\n"
    "at the top of GAME DOCUMENTS.\n"
    "\n"
    "Check it after updates to see\n"
    "if your copy is current.");

static const struct GameDocumentsEntry sGameDocs_Features[] =
{
    { sGameDocs_Feat_Version_Title,      sGameDocs_Feat_Version_Desc },
    { sGameDocs_Feat_Challenge_Title,    sGameDocs_Feat_Challenge_Desc },
    { sGameDocs_Feat_RareCandyBox_Title, sGameDocs_Feat_RareCandyBox_Desc },
    { sGameDocs_Feat_GymGimmicks_Title,  sGameDocs_Feat_GymGimmicks_Desc },
};

// ---------------------------------------------------------------------------
// Category table
// ---------------------------------------------------------------------------

static const u8 sGameDocs_CatName_Abilities[]       = _("ABILITIES");
static const u8 sGameDocs_CatName_Moves[]           = _("MOVES");
static const u8 sGameDocs_CatName_PokemonNew[]      = _("NEW POKéMON");
static const u8 sGameDocs_CatName_PokemonChanges[]  = _("BALANCE CHANGES");
static const u8 sGameDocs_CatName_Features[]        = _("FEATURES & QoL");
static const u8 sGameDocs_CatName_Search[]        = _("SEARCH ALL");

static const struct GameDocumentsCategoryInfo sGameDocumentsCategories[GAME_DOCS_CAT_COUNT] =
{
    [GAME_DOCS_CAT_ABILITIES] =
    {
        .name = sGameDocs_CatName_Abilities,
        .entries = sGameDocs_Abilities,
        .count = ARRAY_COUNT(sGameDocs_Abilities),
    },
    [GAME_DOCS_CAT_MOVES] =
    {
        .name = sGameDocs_CatName_Moves,
        .entries = sGameDocs_Moves,
        .count = ARRAY_COUNT(sGameDocs_Moves),
    },
    [GAME_DOCS_CAT_POKEMON_NEW] =
    {
        .name = sGameDocs_CatName_PokemonNew,
        .entries = sGameDocs_PokemonNew,
        .count = ARRAY_COUNT(sGameDocs_PokemonNew),
    },
    [GAME_DOCS_CAT_POKEMON_CHANGES] =
    {
        .name = sGameDocs_CatName_PokemonChanges,
        .entries = sGameDocs_PokemonChanges,
        .count = ARRAY_COUNT(sGameDocs_PokemonChanges),
    },
    [GAME_DOCS_CAT_FEATURES] =
    {
        .name = sGameDocs_CatName_Features,
        .entries = sGameDocs_Features,
        .count = ARRAY_COUNT(sGameDocs_Features),
    },
    [GAME_DOCS_CAT_SEARCH] =
    {
        .name = sGameDocs_CatName_Search,
        .entries = NULL,
        .count = 0,
    },
};

#endif // GUARD_DATA_GAME_DOCUMENTS_ENTRIES_H
