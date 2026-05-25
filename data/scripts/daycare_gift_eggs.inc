@===============================================================================
@ Day Care gift eggs (Route 117)
@
@ - Mystery eggs: random species from ~36-species pool, max 3 per save
@ - Starter egg: random from all 15 starters, once per save
@
@ NPC script: Route117_PokemonDayCare_EventScript_GiftEggAttendant
@ Edit species lists in src/daycare_gift_eggs.c
@===============================================================================

Route117_PokemonDayCare_EventScript_GiftEggAttendant::
	goto DaycareGiftEggs_EventScript_Attendant

DaycareGiftEggs_EventScript_Attendant::
	lock
	faceplayer
	call DaycareGiftEggs_EventScript_UpdateRemaining
	goto_if_eq VAR_TEMP_0, 0, DaycareGiftEggs_EventScript_IntroNoneLeft
	goto_if_eq VAR_TEMP_1, TRUE, DaycareGiftEggs_EventScript_IntroWithStarter
	msgbox DaycareGiftEggs_Text_IntroPoolOnly, MSGBOX_DEFAULT
	goto DaycareGiftEggs_EventScript_ShowMenu

DaycareGiftEggs_EventScript_IntroWithStarter::
	msgbox DaycareGiftEggs_Text_IntroBoth, MSGBOX_DEFAULT
	goto DaycareGiftEggs_EventScript_ShowMenu

DaycareGiftEggs_EventScript_IntroNoneLeft::
	goto_if_eq VAR_TEMP_1, FALSE, DaycareGiftEggs_EventScript_AllClaimed
	msgbox DaycareGiftEggs_Text_IntroStarterOnly, MSGBOX_DEFAULT
	goto DaycareGiftEggs_EventScript_ShowMenu

DaycareGiftEggs_EventScript_AllClaimed::
	msgbox DaycareGiftEggs_Text_AllClaimed, MSGBOX_DEFAULT
	release
	end

DaycareGiftEggs_EventScript_ShowMenu::
	call DaycareGiftEggs_EventScript_UpdateRemaining
	goto_if_eq VAR_TEMP_0, 0, DaycareGiftEggs_EventScript_CheckStarterMenu
	goto_if_eq VAR_TEMP_1, FALSE, DaycareGiftEggs_EventScript_PoolMenuOnly
	goto DaycareGiftEggs_EventScript_FullMenu

DaycareGiftEggs_EventScript_FullMenu::
	multichoice 0, 0, MULTI_DAYCARE_GIFT_EGGS, FALSE
	switch VAR_RESULT
	case 0, DaycareGiftEggs_EventScript_GivePoolEgg
	case 1, DaycareGiftEggs_EventScript_GiveStarterEgg
	case 2, DaycareGiftEggs_EventScript_Cancel
	case 127, DaycareGiftEggs_EventScript_Cancel
DaycareGiftEggs_EventScript_Cancel::
	release
	end

DaycareGiftEggs_EventScript_PoolMenuOnly::
	multichoice 0, 0, MULTI_DAYCARE_GIFT_POOL, FALSE
	switch VAR_RESULT
	case 0, DaycareGiftEggs_EventScript_GivePoolEgg
	case 1, DaycareGiftEggs_EventScript_Cancel
	case 127, DaycareGiftEggs_EventScript_Cancel

DaycareGiftEggs_EventScript_CheckStarterMenu::
	goto_if_eq VAR_TEMP_1, FALSE, DaycareGiftEggs_EventScript_AllClaimed
	goto DaycareGiftEggs_EventScript_StarterMenuOnly

DaycareGiftEggs_EventScript_StarterMenuOnly::
	multichoice 0, 0, MULTI_DAYCARE_GIFT_STARTER, FALSE
	switch VAR_RESULT
	case 0, DaycareGiftEggs_EventScript_GiveStarterEgg
	case 1, DaycareGiftEggs_EventScript_Cancel
	case 127, DaycareGiftEggs_EventScript_Cancel

DaycareGiftEggs_EventScript_GivePoolEgg::
	specialvar VAR_RESULT, GiveDaycareGiftPoolEgg
	compare VAR_RESULT, DAYCARE_GIFT_EGG_SUCCESS
	goto_if_eq DaycareGiftEggs_EventScript_EggReceived
	compare VAR_RESULT, DAYCARE_GIFT_EGG_MAX_REACHED
	goto_if_eq DaycareGiftEggs_EventScript_PoolMaxReached
	goto DaycareGiftEggs_EventScript_NoRoom

DaycareGiftEggs_EventScript_GiveStarterEgg::
	specialvar VAR_RESULT, GiveDaycareGiftStarterEgg
	compare VAR_RESULT, DAYCARE_GIFT_EGG_SUCCESS
	goto_if_eq DaycareGiftEggs_EventScript_EggReceived
	compare VAR_RESULT, DAYCARE_GIFT_EGG_ALREADY_RECEIVED
	goto_if_eq DaycareGiftEggs_EventScript_StarterAlreadyReceived
	goto DaycareGiftEggs_EventScript_NoRoom

DaycareGiftEggs_EventScript_EggReceived::
	bufferspeciesname STR_VAR_1, VAR_0x8004
	playfanfare MUS_LEVEL_UP
	message DaycareGiftEggs_Text_ReceivedEgg
	waitfanfare
	waitbuttonpress
	msgbox DaycareGiftEggs_Text_TakeGoodCare, MSGBOX_DEFAULT
	goto DaycareGiftEggs_EventScript_ShowMenu

DaycareGiftEggs_EventScript_PoolMaxReached::
	msgbox DaycareGiftEggs_Text_PoolMaxReached, MSGBOX_DEFAULT
	goto DaycareGiftEggs_EventScript_ShowMenu

DaycareGiftEggs_EventScript_StarterAlreadyReceived::
	msgbox DaycareGiftEggs_Text_StarterAlreadyReceived, MSGBOX_DEFAULT
	goto DaycareGiftEggs_EventScript_ShowMenu

DaycareGiftEggs_EventScript_NoRoom::
	msgbox DaycareGiftEggs_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

DaycareGiftEggs_EventScript_UpdateRemaining::
	specialvar VAR_TEMP_0, GetDaycareGiftPoolEggsRemaining
	goto_if_set FLAG_DAYCARE_GIFT_STARTER_EGG_RECEIVED, DaycareGiftEggs_EventScript_StarterTaken
	setvar VAR_TEMP_1, TRUE
	return

DaycareGiftEggs_EventScript_StarterTaken::
	setvar VAR_TEMP_1, FALSE
	return

@-------------------------------------------------------------------------------
@ Text
@-------------------------------------------------------------------------------

DaycareGiftEggs_Text_IntroBoth:
	.string "Oh, hello!\n"
	.string "We have gift EGGS today.\p"
	.string "You may take up to three mystery EGGS\n"
	.string "from our collection, and one special\l"
	.string "starter EGG.$"

DaycareGiftEggs_Text_IntroPoolOnly:
	.string "Oh, hello!\n"
	.string "You may still claim mystery EGGS from\l"
	.string "our collection.\p"
	.string "You've already received the starter\n"
	.string "EGG.$"

DaycareGiftEggs_Text_IntroStarterOnly:
	.string "Oh, hello!\n"
	.string "You've taken all three mystery EGGS,\l"
	.string "but you may still claim the starter EGG.$"

DaycareGiftEggs_Text_AllClaimed:
	.string "You've already claimed all of our\n"
	.string "gift EGGS. Take good care of them!$"

DaycareGiftEggs_Text_ReceivedEgg:
	.string "Received a {STR_VAR_1} EGG!$"

DaycareGiftEggs_Text_TakeGoodCare:
	.string "Please take good care of it!$"

DaycareGiftEggs_Text_PoolMaxReached:
	.string "You've already taken three mystery\n"
	.string "EGGS. That's the limit!$"

DaycareGiftEggs_Text_StarterAlreadyReceived:
	.string "You've already received the starter\n"
	.string "EGG.$"

DaycareGiftEggs_Text_NoRoom:
	.string "You don't have room for another EGG.\n"
	.string "Make space in your party and come back.$"
