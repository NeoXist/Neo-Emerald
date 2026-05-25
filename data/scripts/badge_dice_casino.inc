@===============================================================================
@ Rustboro Badge Dice Casino
@
@ Each gym badge unlocks one prize pool. Only earned badges appear in the menu.
@ Edit the species lists in the Roll* scripts below (randomelement arguments).
@
@ Badge          | Flag              | Pool
@ ---------------|-------------------|------------------------------------------
@ Stone          | FLAG_BADGE01_GET  | Avian Pokémon
@ Knuckle        | FLAG_BADGE02_GET  | Feline & Canine Pokémon
@ Terra          | FLAG_BADGE03_GET  | Non-binary Pokémon
@ Verdant        | FLAG_BADGE04_GET  | Amorphous Pokémon
@ Silkweave      | FLAG_BADGE05_GET  | Grass-type starters
@ Glimmer        | FLAG_BADGE06_GET  | Fire-type starters
@ Mind           | FLAG_BADGE07_GET  | Water-type starters
@ Draconian      | FLAG_BADGE08_GET  | Pseudolegendaries
@===============================================================================

.set BADGE_DICE_CASINO_LEVEL, 10
.set CASINO_POOL_AVIAN, 0
.set CASINO_POOL_FELINE_CANINE, 1
.set CASINO_POOL_NON_BINARY, 2
.set CASINO_POOL_AMORPHOUS, 3
.set CASINO_POOL_GRASS_STARTERS, 4
.set CASINO_POOL_FIRE_STARTERS, 5
.set CASINO_POOL_WATER_STARTERS, 6
.set CASINO_POOL_PSEUDOLEGENDARIES, 7
.set CASINO_POOL_CANCEL, 255

@-------------------------------------------------------------------------------
@ Entry point — wire your map NPC script to this label.
@-------------------------------------------------------------------------------

BadgeDiceCasino_EventScript_Attendant::
	lock
	faceplayer
	call BadgeDiceCasino_EventScript_HasAnyBadge
	goto_if_eq VAR_RESULT, FALSE, BadgeDiceCasino_EventScript_NoBadges
	msgbox BadgeDiceCasino_Text_Welcome, MSGBOX_DEFAULT
	goto BadgeDiceCasino_EventScript_ShowMenu

BadgeDiceCasino_EventScript_NoBadges::
	msgbox BadgeDiceCasino_Text_NeedBadge, MSGBOX_DEFAULT
	release
	end

@-------------------------------------------------------------------------------
@ Dynamic menu (only shows pools for badges you have earned)
@-------------------------------------------------------------------------------

BadgeDiceCasino_EventScript_ShowMenu::
	message BadgeDiceCasino_Text_ChoosePool
	waitmessage
	goto_if_set FLAG_BADGE01_GET, BadgeDiceCasino_EventScript_PushAvian
	goto BadgeDiceCasino_EventScript_CheckBadge02

BadgeDiceCasino_EventScript_PushAvian::
	dynmultipush BadgeDiceCasino_Text_Avian, CASINO_POOL_AVIAN

BadgeDiceCasino_EventScript_CheckBadge02::
	goto_if_set FLAG_BADGE02_GET, BadgeDiceCasino_EventScript_PushFelineCanine
	goto BadgeDiceCasino_EventScript_CheckBadge03

BadgeDiceCasino_EventScript_PushFelineCanine::
	dynmultipush BadgeDiceCasino_Text_FelineCanine, CASINO_POOL_FELINE_CANINE

BadgeDiceCasino_EventScript_CheckBadge03::
	goto_if_set FLAG_BADGE03_GET, BadgeDiceCasino_EventScript_PushNonBinary
	goto BadgeDiceCasino_EventScript_CheckBadge04

BadgeDiceCasino_EventScript_PushNonBinary::
	dynmultipush BadgeDiceCasino_Text_NonBinary, CASINO_POOL_NON_BINARY

BadgeDiceCasino_EventScript_CheckBadge04::
	goto_if_set FLAG_BADGE04_GET, BadgeDiceCasino_EventScript_PushAmorphous
	goto BadgeDiceCasino_EventScript_CheckBadge05

BadgeDiceCasino_EventScript_PushAmorphous::
	dynmultipush BadgeDiceCasino_Text_Amorphous, CASINO_POOL_AMORPHOUS

BadgeDiceCasino_EventScript_CheckBadge05::
	goto_if_set FLAG_BADGE05_GET, BadgeDiceCasino_EventScript_PushGrassStarters
	goto BadgeDiceCasino_EventScript_CheckBadge06

BadgeDiceCasino_EventScript_PushGrassStarters::
	dynmultipush BadgeDiceCasino_Text_GrassStarters, CASINO_POOL_GRASS_STARTERS

BadgeDiceCasino_EventScript_CheckBadge06::
	goto_if_set FLAG_BADGE06_GET, BadgeDiceCasino_EventScript_PushFireStarters
	goto BadgeDiceCasino_EventScript_CheckBadge07

BadgeDiceCasino_EventScript_PushFireStarters::
	dynmultipush BadgeDiceCasino_Text_FireStarters, CASINO_POOL_FIRE_STARTERS

BadgeDiceCasino_EventScript_CheckBadge07::
	goto_if_set FLAG_BADGE07_GET, BadgeDiceCasino_EventScript_PushWaterStarters
	goto BadgeDiceCasino_EventScript_CheckBadge08

BadgeDiceCasino_EventScript_PushWaterStarters::
	dynmultipush BadgeDiceCasino_Text_WaterStarters, CASINO_POOL_WATER_STARTERS

BadgeDiceCasino_EventScript_CheckBadge08::
	goto_if_set FLAG_BADGE08_GET, BadgeDiceCasino_EventScript_PushPseudolegendaries
	goto BadgeDiceCasino_EventScript_FinishMenu

BadgeDiceCasino_EventScript_PushPseudolegendaries::
	dynmultipush BadgeDiceCasino_Text_Pseudolegendaries, CASINO_POOL_PSEUDOLEGENDARIES

BadgeDiceCasino_EventScript_FinishMenu::
	dynmultipush BadgeDiceCasino_Text_Cancel, CASINO_POOL_CANCEL
	dynmultistack 0, 0, FALSE, 6, 0, 0, DYN_MULTICHOICE_CB_NONE
	closemessage
	compare VAR_RESULT, CASINO_POOL_CANCEL
	goto_if_eq BadgeDiceCasino_EventScript_Cancel
	switch VAR_RESULT
	case CASINO_POOL_AVIAN, BadgeDiceCasino_EventScript_RollAvian
	case CASINO_POOL_FELINE_CANINE, BadgeDiceCasino_EventScript_RollFelineCanine
	case CASINO_POOL_NON_BINARY, BadgeDiceCasino_EventScript_RollNonBinary
	case CASINO_POOL_AMORPHOUS, BadgeDiceCasino_EventScript_RollAmorphous
	case CASINO_POOL_GRASS_STARTERS, BadgeDiceCasino_EventScript_RollGrassStarters
	case CASINO_POOL_FIRE_STARTERS, BadgeDiceCasino_EventScript_RollFireStarters
	case CASINO_POOL_WATER_STARTERS, BadgeDiceCasino_EventScript_RollWaterStarters
	case CASINO_POOL_PSEUDOLEGENDARIES, BadgeDiceCasino_EventScript_RollPseudolegendaries
	release
	end

BadgeDiceCasino_EventScript_Cancel::
	release
	end

@-------------------------------------------------------------------------------
@ Species pools — replace placeholders with your full lists.
@-------------------------------------------------------------------------------

BadgeDiceCasino_EventScript_RollAvian::
	@ Stone Badge — Avian Pokémon
	randomelement SPECIES_PIDGEY, SPECIES_FARFETCH'D, SPECIES_TAILLOW, SPECIES_WINGULL, SPECIES_SWABLU, SPECIES_VULLABY, SPECIES_STARLY, SPECIES_PIDOVE, SPECIES_ARCHEN, SPECIES_DUCKLETT, SPECIES_FLETCHLING, SPECIES_ROOKIDEE, SPECIES_WATTREL, SPECIES_FLITTLE, SPECIES_SKARMORY, SPECIES_HAWLUCHA
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

BadgeDiceCasino_EventScript_RollFelineCanine::
	@ Knuckle Badge — Feline & Canine Pokémon
	randomelement SPECIES_MEOWTH_GALAR, SPECIES_SKITTY, SPECIES_POOCHYENA, SPECIES_VULPIX, SPECIES_VULPIX_ALOLA, SPECIES_GROWLITHE_HISUI, SPECIES_HOUNDOUR, SPECIES_ELECTRIKE, SPECIES_ZANGOOSE, SPECIES_ABSOL, SPECIES_SHINX, SPECIES_RIOLU, SPECIES_PURRLOIN, SPECIES_ZORUA_HISUI, SPECIES_LITLEO, SPECIES_ESPURR, SPECIES_ROCKRUFF, SPECIES_NICKIT
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

BadgeDiceCasino_EventScript_RollNonBinary::
	@ Terra Badge — Non-binary Pokémon
	randomelement SPECIES_VOLTORB_HISUI, SPECIES_SHEDINJA, SPECIES_LUNATONE, SPECIES_SOLROCK, SPECIES_BALTOY, SPECIES_BELDUM, SPECIES_ROTOM, SPECIES_KLINK, SPECIES_CRYOGONAL, SPECIES_GOLETT, SPECIES_CARBINK, SPECIES_MINIOR_CORE_RED, SPECIES_MINIOR_CORE_ORANGE, SPECIES_MINIOR_CORE_YELLOW, SPECIES_MINIOR_CORE_GREEN, SPECIES_MINIOR_CORE_BLUE, SPECIES_MINIOR_CORE_INDIGO, SPECIES_MINIOR_CORE_VIOLET, SPECIES_DHELMISE, SPECIES_SINISTEA, SPECIES_FALINKS
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

BadgeDiceCasino_EventScript_RollAmorphous::
	@ Verdant Badge — Amorphous Pokémon
	randomelement SPECIES_MISDREAVUS, SPECIES_GULPIN, SPECIES_SHUPPET, SPECIES_DUSKULL, SPECIES_CHINGLING, SPECIES_DRIFLOON, SPECIES_ROTOM, SPECIES_SOLOSIS, SPECIES_TYNAMO, SPECIES_LITWICK, SPECIES_SANDYGAST, SPECIES_RALTS, SPECIES_DREEPY, SPECIES_SINISTEA
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

BadgeDiceCasino_EventScript_RollGrassStarters::
	@ Silkweave Badge — Grass-type starters
	randomelement SPECIES_TREECKO, SPECIES_CHIKORITA, SPECIES_SNIVY, SPECIES_TURTWIG, SPECIES_SPRIGATITO
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

BadgeDiceCasino_EventScript_RollFireStarters::
	@ Glimmer Badge — Fire-type starters
	randomelement SPECIES_TORCHIC, SPECIES_CYNDAQUIL, SPECIES_TEPIG, SPECIES_CHIMCHAR, SPECIES_FENNEKIN
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

BadgeDiceCasino_EventScript_RollWaterStarters::
	@ Mind Badge — Water-type starters
	randomelement SPECIES_MUDKIP, SPECIES_TOTODILE, SPECIES_POPPLIO, SPECIES_OSHAWOTT, SPECIES_PIPLUP
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

BadgeDiceCasino_EventScript_RollPseudolegendaries::
	@ Draconian Badge — Pseudolegendaries
	randomelement SPECIES_LARVITAR, SPECIES_BELDUM, SPECIES_BAGON, SPECIES_GIBLE, SPECIES_DEINO, SPECIES_JANGMO-O, SPECIES_DREEPY, SPECIES_FRIGIBAX
	copyvar VAR_TEMP_1, VAR_RESULT
	goto BadgeDiceCasino_EventScript_ConfirmRoll

@-------------------------------------------------------------------------------
@ Confirm roll and give Pokémon
@-------------------------------------------------------------------------------

BadgeDiceCasino_EventScript_ConfirmRoll::
	bufferspeciesname STR_VAR_1, VAR_TEMP_1
	msgbox BadgeDiceCasino_Text_ConfirmRoll, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BadgeDiceCasino_EventScript_ShowMenu
	call BadgeDiceCasino_EventScript_GiveMon
	release
	end

BadgeDiceCasino_EventScript_GiveMon::
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_TEMP_1
	givemon VAR_TEMP_1, BADGE_DICE_CASINO_LEVEL
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, BadgeDiceCasino_EventScript_GiveParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, BadgeDiceCasino_EventScript_GivePC
	goto Common_EventScript_NoMoreRoomForPokemon

BadgeDiceCasino_EventScript_GiveParty::
	call BadgeDiceCasino_EventScript_PlayFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BadgeDiceCasino_EventScript_DoneGiving
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto BadgeDiceCasino_EventScript_DoneGiving

BadgeDiceCasino_EventScript_GivePC::
	call BadgeDiceCasino_EventScript_PlayFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BadgeDiceCasino_EventScript_TransferPC
	call Common_EventScript_NameReceivedBoxMon
	goto BadgeDiceCasino_EventScript_TransferPC

BadgeDiceCasino_EventScript_TransferPC::
	call Common_EventScript_TransferredToPC
	goto BadgeDiceCasino_EventScript_DoneGiving

BadgeDiceCasino_EventScript_DoneGiving::
	return

BadgeDiceCasino_EventScript_PlayFanfare::
	bufferspeciesname STR_VAR_2, VAR_TEMP_1
	playfanfare MUS_OBTAIN_ITEM
	message BadgeDiceCasino_Text_Received
	waitmessage
	waitfanfare
	return

@-------------------------------------------------------------------------------
@ Helpers
@-------------------------------------------------------------------------------

BadgeDiceCasino_EventScript_HasAnyBadge::
	setvar VAR_RESULT, FALSE
	goto_if_set FLAG_BADGE01_GET, BadgeDiceCasino_EventScript_FoundBadge
	goto_if_set FLAG_BADGE02_GET, BadgeDiceCasino_EventScript_FoundBadge
	goto_if_set FLAG_BADGE03_GET, BadgeDiceCasino_EventScript_FoundBadge
	goto_if_set FLAG_BADGE04_GET, BadgeDiceCasino_EventScript_FoundBadge
	goto_if_set FLAG_BADGE05_GET, BadgeDiceCasino_EventScript_FoundBadge
	goto_if_set FLAG_BADGE06_GET, BadgeDiceCasino_EventScript_FoundBadge
	goto_if_set FLAG_BADGE07_GET, BadgeDiceCasino_EventScript_FoundBadge
	goto_if_set FLAG_BADGE08_GET, BadgeDiceCasino_EventScript_FoundBadge
	return

BadgeDiceCasino_EventScript_FoundBadge::
	setvar VAR_RESULT, TRUE
	return

@-------------------------------------------------------------------------------
@ Text
@-------------------------------------------------------------------------------

BadgeDiceCasino_Text_Welcome:
	.string "Welcome to the BADGE DICE counter!\p"
	.string "Each gym BADGE you've earned lets you\n"
	.string "roll for a random POKéMON from that\l"
	.string "trainer's specialty pool.$"

BadgeDiceCasino_Text_NeedBadge:
	.string "Come back after you've earned your\n"
	.string "first gym BADGE!$"

BadgeDiceCasino_Text_ChoosePool:
	.string "Which BADGE pool do you want to roll?$"

BadgeDiceCasino_Text_Avian:
	.string "Stone BADGE: Avian POKéMON$"

BadgeDiceCasino_Text_FelineCanine:
	.string "Knuckle BADGE: Feline & Canine$"

BadgeDiceCasino_Text_NonBinary:
	.string "Terra BADGE: Non-binary POKéMON$"

BadgeDiceCasino_Text_Amorphous:
	.string "Verdant BADGE: Amorphous POKéMON$"

BadgeDiceCasino_Text_GrassStarters:
	.string "Silkweave BADGE: Grass starters$"

BadgeDiceCasino_Text_FireStarters:
	.string "Glimmer BADGE: Fire starters$"

BadgeDiceCasino_Text_WaterStarters:
	.string "Mind BADGE: Water starters$"

BadgeDiceCasino_Text_Pseudolegendaries:
	.string "Draconian BADGE: Pseudolegendaries$"

BadgeDiceCasino_Text_Cancel:
	.string "Cancel$"

BadgeDiceCasino_Text_ConfirmRoll:
	.string "The dice landed on {STR_VAR_1}!\n"
	.string "Take this POKéMON?$"

BadgeDiceCasino_Text_Received:
	.string "{PLAYER} received the {STR_VAR_2}!$"
