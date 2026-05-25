@===============================================================================
@ Category trades (patron gifts)
@
@ Before calling CategoryTrade_EventScript_Start, set:
@   VAR_0x8008 = trade ID from constants/category_trades.h
@
@ Example NPC:
@   lock
@   faceplayer
@   setvar VAR_0x8008, CATEGORY_TRADE_FIELD_POOCHYENA
@   goto CategoryTrade_EventScript_Start
@===============================================================================

CategoryTrade_EventScript_Start::
	special BufferCategoryTradeInfo
	msgbox CategoryTrade_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CategoryTrade_EventScript_Decline
	getpartysize
	goto_if_eq VAR_RESULT, 1, CategoryTrade_EventScript_OnlyMon
	chooseboxmon SELECT_PC_MON_NORMAL
	waitstate
	lock
	faceplayer
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, CategoryTrade_EventScript_Decline
	specialvar VAR_RESULT, CheckCategoryTradeOffer
	goto_if_eq VAR_RESULT, FALSE, CategoryTrade_EventScript_WrongMon
	special CreateCategoryTradePokemon
	special DoInGameTradeScene
	waitstate
	lock
	faceplayer
	msgbox CategoryTrade_Text_Complete, MSGBOX_DEFAULT
	release
	end

CategoryTrade_EventScript_Decline::
	msgbox CategoryTrade_Text_Decline, MSGBOX_DEFAULT
	release
	end

CategoryTrade_EventScript_WrongMon::
	msgbox CategoryTrade_Text_WrongMon, MSGBOX_DEFAULT
	release
	end

CategoryTrade_EventScript_OnlyMon::
	msgbox CategoryTrade_Text_OnlyMon, MSGBOX_DEFAULT
	release
	end

@-------------------------------------------------------------------------------
@ Text
@-------------------------------------------------------------------------------

CategoryTrade_Text_Offer:
	.string "I seek {STR_VAR_1}.\n"
	.string "In return, you shall receive {STR_VAR_2},\l"
	.string "nicknamed {STR_VAR_3}.\p"
	.string "Do we have a deal?$"

CategoryTrade_Text_Complete:
	.string "A fair exchange.\n"
	.string "Take good care of {STR_VAR_3}.$"

CategoryTrade_Text_Decline:
	.string "Return when you are ready.$"

CategoryTrade_Text_WrongMon:
	.string "That POKéMON does not meet my terms.$"

CategoryTrade_Text_OnlyMon:
	.string "You cannot part with your only POKéMON.$"
