RustboroCity_GameCorner_MapScripts::
	.byte 0

RustboroCity_GameCorner_EventScript_DiceAttendant::
	goto BadgeDiceCasino_EventScript_Attendant

RustboroCity_GameCorner_EventScript_Woman::
	msgbox RustboroCity_GameCorner_Text_GoodLuck, MSGBOX_NPC
	end

RustboroCity_GameCorner_Text_GoodLuck:
	.string "Good luck at the dice counter!$"
