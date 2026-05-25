@===============================================================================
@ Shared fossil pool (Desert Underpass + Mirage Tower 4F)
@
@ Set VAR_0x8008 to FOSSIL_POOL_LOCATION_* before FossilPool_EventScript_TakeFossil,
@ or use the location-specific entry points below.
@===============================================================================

FossilPool_EventScript_DesertUnderpass::
	lock
	faceplayer
	setvar VAR_0x8008, FOSSIL_POOL_LOCATION_DESERT_UNDERPASS
	goto FossilPool_EventScript_TakeFossil

FossilPool_EventScript_MirageTower::
	lock
	faceplayer
	setvar VAR_0x8008, FOSSIL_POOL_LOCATION_MIRAGE_TOWER
	goto FossilPool_EventScript_TakeFossil

FossilPool_EventScript_TakeFossil::
	special TryTakeRandomFossilFromPool
	goto_if_eq VAR_RESULT, FALSE, FossilPool_EventScript_Empty
	bufferitemname STR_VAR_1, VAR_0x8004
	msgbox FossilPool_Text_FoundFossil, MSGBOX_DEFAULT
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special ConfirmFossilPoolTake
	special FossilPool_UpdateVisibility
	goto_if_eq VAR_0x8008, FOSSIL_POOL_LOCATION_MIRAGE_TOWER, FossilPool_EventScript_MirageCollapse
	removeobject LOCALID_UNDERPASS_FOSSIL
	release
	end

FossilPool_EventScript_MirageCollapse::
	closemessage
	removeobject LOCALID_MIRAGE_ROOT_FOSSIL
	delay 30
	goto MirageTower_4F_EventScript_CollapseMirageTower

FossilPool_EventScript_Empty::
	msgbox FossilPool_Text_Empty, MSGBOX_DEFAULT
	release
	end

FossilPool_Text_FoundFossil:
	.string "{PLAYER} found a {STR_VAR_1}!\p"
	.string "{PLAYER} put the {STR_VAR_1} away\n"
	.string "in the BAG's ITEMS POCKET.$"

FossilPool_Text_Empty:
	.string "There is nothing here anymore.$"
