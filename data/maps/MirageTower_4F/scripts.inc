MirageTower_4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MirageTower_4F_OnTransition
	.byte 0

MirageTower_4F_OnTransition:
	special FossilPool_UpdateVisibility
	end

MirageTower_4F_EventScript_RootFossil::
	goto FossilPool_EventScript_MirageTower

MirageTower_4F_EventScript_ClawFossil::
	goto FossilPool_EventScript_MirageTower

MirageTower_4F_EventScript_CollapseMirageTower::
	setvar VAR_0x8004, 1   @ vertical pan
	setvar VAR_0x8005, 1   @ horizontal pan
	setvar VAR_0x8006, 32  @ num shakes
	setvar VAR_0x8007, 2   @ shake delay
	special ShakeCamera
	waitstate
	special DoMirageTowerCeilingCrumble
	waitstate
	setvar VAR_MIRAGE_TOWER_STATE, 1
	clearflag FLAG_LANDMARK_MIRAGE_TOWER
	warp MAP_ROUTE111, 19, 59
	waitstate
	release
	end
