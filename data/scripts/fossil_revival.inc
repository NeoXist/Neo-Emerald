@===============================================================================
@ Shared fossil revival (Devon Corp 2F + Slateport City)
@
@ Set VAR_0x8008 to FOSSIL_REVIVAL_DEVON or FOSSIL_REVIVAL_SLATEPORT before entry.
@===============================================================================

FossilRevival_EventScript_Devon::
	setvar VAR_0x8008, FOSSIL_REVIVAL_DEVON
	goto FossilRevival_EventScript_Researcher

FossilRevival_EventScript_Slateport::
	setvar VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT
	goto FossilRevival_EventScript_Researcher

FossilRevival_EventScript_Researcher::
	lock
	faceplayer
	special FossilRevival_AdvanceReadyIfRegenerating
	specialvar VAR_TEMP_0, FossilRevival_GetState
	goto_if_eq VAR_TEMP_0, FOSSIL_REVIVAL_STATE_READY, FossilRevival_EventScript_Collect
	goto_if_eq VAR_TEMP_0, FOSSIL_REVIVAL_STATE_REGENERATING, FossilRevival_EventScript_Waiting
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonIntro
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT, FossilRevival_EventScript_SlateportIntro
	specialvar VAR_RESULT, FossilRevival_HasAnyFossilInBag
	goto_if_eq VAR_RESULT, FALSE, FossilRevival_EventScript_NoFossil
	call FossilRevival_EventScript_NoticeFossil
	msgbox FossilRevival_Text_WantToRevive, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FossilRevival_EventScript_Decline
	goto FossilRevival_EventScript_ChooseFossil

FossilRevival_EventScript_NoticeFossil::
	closemessage
	playse SE_PIN
	goto_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonExclamation
	applymovement LOCALID_SLATEPORT_FOSSIL_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SLATEPORT_FOSSIL_SCIENTIST, Common_Movement_Delay48
	waitmovement 0
	return

FossilRevival_EventScript_DevonExclamation::
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_Delay48
	waitmovement 0
	return

FossilRevival_EventScript_ChooseFossil::
	specialvar VAR_TEMP_0, FossilRevival_CountFossilsInBag
	goto_if_eq VAR_TEMP_0, 1, FossilRevival_EventScript_SelectOnlyFossil
	goto_if_eq VAR_TEMP_0, 0, FossilRevival_EventScript_Decline
	message RustboroCity_DevonCorp_2F_Text_TwoFossilsPickOne
	waitmessage
	goto FossilRevival_EventScript_BuildMenu

FossilRevival_EventScript_SelectOnlyFossil::
	specialvar VAR_RESULT, FossilRevival_GetOnlyFossilIndex
	goto FossilRevival_EventScript_SubmitFossil

FossilRevival_EventScript_BuildMenu::
	checkitem ITEM_ROOT_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushRoot
	checkitem ITEM_CLAW_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushClaw
	checkitem ITEM_SKULL_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushSkull
	checkitem ITEM_ARMOR_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushArmor
	checkitem ITEM_COVER_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushCover
	checkitem ITEM_PLUME_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushPlume
	checkitem ITEM_JAW_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushJaw
	checkitem ITEM_SAIL_FOSSIL
	call_if_eq VAR_RESULT, TRUE, FossilRevival_EventScript_PushSail
	dynmultipush FossilRevival_Text_Cancel, FOSSIL_REVIVAL_MENU_CANCEL
	dynmultistack 0, 0, FALSE, 6, 0, 0, DYN_MULTICHOICE_CB_NONE
	compare VAR_RESULT, FOSSIL_REVIVAL_MENU_CANCEL
	goto_if_eq FossilRevival_EventScript_Decline
	goto FossilRevival_EventScript_SubmitFossil

FossilRevival_EventScript_PushRoot::
	bufferitemname gStringVar1, ITEM_ROOT_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_ROOT
	return

FossilRevival_EventScript_PushClaw::
	bufferitemname gStringVar1, ITEM_CLAW_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_CLAW
	return

FossilRevival_EventScript_PushSkull::
	bufferitemname gStringVar1, ITEM_SKULL_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_SKULL
	return

FossilRevival_EventScript_PushArmor::
	bufferitemname gStringVar1, ITEM_ARMOR_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_ARMOR
	return

FossilRevival_EventScript_PushCover::
	bufferitemname gStringVar1, ITEM_COVER_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_COVER
	return

FossilRevival_EventScript_PushPlume::
	bufferitemname gStringVar1, ITEM_PLUME_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_PLUME
	return

FossilRevival_EventScript_PushJaw::
	bufferitemname gStringVar1, ITEM_JAW_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_JAW
	return

FossilRevival_EventScript_PushSail::
	bufferitemname gStringVar1, ITEM_SAIL_FOSSIL
	dynmultipush gStringVar1, FOSSIL_REVIVAL_SAIL
	return

FossilRevival_EventScript_SubmitFossil::
	special FossilRevival_SubmitSelectedFossil
	goto_if_eq VAR_RESULT, FALSE, FossilRevival_EventScript_Decline
	bufferitemname STR_VAR_1, VAR_0x8004
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonHandedMsg
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT, FossilRevival_EventScript_SlateportHandedMsg
	release
	end

FossilRevival_EventScript_DevonHandedMsg::
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_SlateportHandedMsg::
	msgbox FossilRevival_Text_HandedFossil, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_Waiting::
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonWaitingMsg
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT, FossilRevival_EventScript_SlateportWaitingMsg
	release
	end

FossilRevival_EventScript_DevonWaitingMsg::
	msgbox RustboroCity_DevonCorp_2F_Text_FossilRegeneratorTakesTime, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_SlateportWaitingMsg::
	msgbox FossilRevival_Text_RegeneratorTakesTime, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_Collect::
	specialvar VAR_TEMP_1, FossilRevival_GetPendingSpecies
	bufferspeciesname STR_VAR_2, VAR_TEMP_1
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonReadyMsg
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT, FossilRevival_EventScript_SlateportReadyMsg
	goto FossilRevival_EventScript_GiveMon

FossilRevival_EventScript_DevonReadyMsg::
	msgbox RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_SlateportReadyMsg::
	msgbox FossilRevival_Text_FossilizedMonBroughtBackToLife, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_GiveMon::
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_TEMP_1
	givemon VAR_TEMP_1, FOSSIL_REVIVAL_LEVEL
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, FossilRevival_EventScript_GiveParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, FossilRevival_EventScript_GivePC
	goto Common_EventScript_NoMoreRoomForPokemon

FossilRevival_EventScript_GiveParty::
	call FossilRevival_EventScript_ReceivedFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FossilRevival_EventScript_FinishParty
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto FossilRevival_EventScript_FinishParty

FossilRevival_EventScript_GivePC::
	call FossilRevival_EventScript_ReceivedFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FossilRevival_EventScript_FinishPC
	call Common_EventScript_NameReceivedBoxMon
	goto FossilRevival_EventScript_FinishPC

FossilRevival_EventScript_FinishPC::
	call Common_EventScript_TransferredToPC
	goto FossilRevival_EventScript_Finish

FossilRevival_EventScript_FinishParty::
	special FossilRevival_FinishRevival
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	release
	end

FossilRevival_EventScript_Finish::
	special FossilRevival_FinishRevival
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	release
	end

FossilRevival_EventScript_ReceivedFanfare::
	playfanfare MUS_OBTAIN_ITEM
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonReceivedMsg
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT, FossilRevival_EventScript_SlateportReceivedMsg
	waitfanfare
	bufferspeciesname STR_VAR_1, VAR_TEMP_1
	return

FossilRevival_EventScript_DevonReceivedMsg::
	message RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher
	waitmessage
	return

FossilRevival_EventScript_SlateportReceivedMsg::
	message FossilRevival_Text_ReceivedMon
	waitmessage
	return

FossilRevival_EventScript_DevonIntro::
	msgbox RustboroCity_DevonCorp_2F_Text_DevelopDeviceToResurrectFossils, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_SlateportIntro::
	msgbox FossilRevival_Text_Intro, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_NoFossil::
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonNoFossil
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT, FossilRevival_EventScript_SlateportNoFossil
	release
	end

FossilRevival_EventScript_DevonNoFossil::
	@ Devon intro already shown or show develop text only when no fossil
	return

FossilRevival_EventScript_SlateportNoFossil::
	msgbox FossilRevival_Text_NoFossil, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_Decline::
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_DEVON, FossilRevival_EventScript_DevonDecline
	call_if_eq VAR_0x8008, FOSSIL_REVIVAL_SLATEPORT, FossilRevival_EventScript_SlateportDecline
	release
	end

FossilRevival_EventScript_DevonDecline::
	msgbox RustboroCity_DevonCorp_2F_Text_OhIsThatSo, MSGBOX_DEFAULT
	return

FossilRevival_EventScript_SlateportDecline::
	msgbox FossilRevival_Text_Decline, MSGBOX_DEFAULT
	return

FossilRevival_Text_WantToRevive:
	.string "Wait! That thing you have there…\n"
	.string "Is that a POKéMON fossil?\p"
	.string "Would you like to bring that POKéMON\n"
	.string "back to life?$"

FossilRevival_Text_Cancel:
	.string "CANCEL$"

FossilRevival_Text_HandedFossil:
	.string "Excellent!\n"
	.string "Let's do this right away.\p"
	.string "{PLAYER} handed the {STR_VAR_1} to\n"
	.string "the RESEARCHER.$"

FossilRevival_Text_RegeneratorTakesTime:
	.string "The FOSSIL REGENERATOR takes a long\n"
	.string "time to work.\p"
	.string "Why don't you look around SLATEPORT\n"
	.string "for a while?$"

FossilRevival_Text_FossilizedMonBroughtBackToLife:
	.string "Thanks for waiting!\p"
	.string "Your fossilized POKéMON has been\n"
	.string "brought back to life!\p"
	.string "The fossil was an ancient POKéMON.\n"
	.string "{STR_VAR_2}, it was!$"

FossilRevival_Text_ReceivedMon:
	.string "{PLAYER} received {STR_VAR_1} from\n"
	.string "the RESEARCHER.$"

FossilRevival_Text_Intro:
	.string "I study ancient POKéMON fossils.\p"
	.string "If you have a fossil, I can restore\n"
	.string "the POKéMON for you.$"

FossilRevival_Text_NoFossil:
	.string "If you find a fossil, bring it here.\n"
	.string "I'll restore the POKéMON for you.$"

FossilRevival_Text_Decline:
	.string "Oh, is that so?\p"
	.string "Come back if you change your mind.$"
