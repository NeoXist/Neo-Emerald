#include "global.h"
#include "challenge_option_menu.h"
#include "game_options.h"
#include "text.h"
#include "window.h"
#include "constants/game_options.h"

#define WIN_OPTIONS 1

static const u8 gText_ChallengeHeader[] = _("CHALLENGE");
static const u8 gText_ChallengeLrHint[] = _("L/R: OPTION");
static const u8 gText_ChallengeDifficulty[] = _("DIFFICULTY");
static const u8 gText_ChallengeEvs[] = _("EVs");
static const u8 gText_ChallengeLevelCaps[] = _("LEVEL CAPS");
static const u8 gText_ChallengeDoubleExp[] = _("DOUBLE EXP");
static const u8 gText_ChallengeGymGimmicks[] = _("GYM GIMMICKS");
static const u8 gText_ChallengeEnemyIvs[] = _("ENEMY IVs");
static const u8 gText_ChallengeInfiniteMoney[] = _("INFINITE MONEY");
static const u8 gText_ChallengeInfiniteRareCandy[] = _("RARE CANDY BOX");
static const u8 gText_ChallengeCancel[] = _("CANCEL");
static const u8 gText_ChallengeNormal[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}NORMAL");
static const u8 gText_ChallengeHard[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}HARD");
static const u8 gText_ChallengeOn[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}ON");
static const u8 gText_ChallengeOff[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}OFF");
static const u8 gText_ChallengeIvParty[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}PARTY");
static const u8 gText_ChallengeIvMax[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}MAX");
static const u8 gText_ChallengeIvZero[] = _("{COLOR GREEN}{SHADOW LIGHT_GREEN}ZERO");
static const u8 gText_ChallengeLocked[] = _("{COLOR RED}{SHADOW LIGHT_RED}LOCKED");

static void DrawChoice(const u8 *text, u8 y, u8 style)
{
    u8 dst[32];
    u16 i;

    for (i = 0; text[i] != EOS && i < ARRAY_COUNT(dst) - 1; i++)
        dst[i] = text[i];
    if (style != 0)
    {
        dst[2] = TEXT_COLOR_RED;
        dst[5] = TEXT_COLOR_LIGHT_RED;
    }
    dst[i] = EOS;
    AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, dst, 104, y + 1, TEXT_SKIP_DRAW, NULL);
}

static void DrawOnOff(u8 y, u8 enabled, bool8 selected)
{
    DrawChoice(gText_ChallengeOff, y, selected && !enabled);
    DrawChoice(gText_ChallengeOn, y, selected && enabled);
}

static void DrawDifficulty(u8 y, u8 difficulty, bool8 selected, bool8 locked)
{
    if (locked)
    {
        DrawChoice(gText_ChallengeLocked, y, selected);
        return;
    }

    DrawChoice(gText_ChallengeNormal, y, selected && difficulty == GAME_DIFF_NORMAL);
    DrawChoice(gText_ChallengeHard, y, selected && difficulty == GAME_DIFF_HARD);
}

static void DrawTrainerIvMode(u8 y, u8 mode, bool8 selected)
{
    DrawChoice(gText_ChallengeIvParty, y, selected && mode == TRAINER_IV_NORMAL);
    DrawChoice(gText_ChallengeIvMax, y, selected && mode == TRAINER_IV_MAX);
    DrawChoice(gText_ChallengeIvZero, y, selected && mode == TRAINER_IV_ZERO);
}

u8 ChallengeOptionMenu_GetItemCount(const struct GameOptions *options)
{
    if (options->difficulty == GAME_DIFF_HARD)
        return 3;
    return 9;
}

static const u8 *const sChallengeLabelsHard[] =
{
    gText_ChallengeDifficulty,
    gText_ChallengeGymGimmicks,
    gText_ChallengeCancel,
};

static const u8 *const sChallengeLabelsNormal[] =
{
    gText_ChallengeDifficulty,
    gText_ChallengeEvs,
    gText_ChallengeLevelCaps,
    gText_ChallengeDoubleExp,
    gText_ChallengeGymGimmicks,
    gText_ChallengeEnemyIvs,
    gText_ChallengeInfiniteMoney,
    gText_ChallengeInfiniteRareCandy,
    gText_ChallengeCancel,
};

void ChallengeOptionMenu_DrawAll(const struct GameOptions *options, u8 selection, bool8 difficultyLocked)
{
    u8 i;
    u8 count = ChallengeOptionMenu_GetItemCount(options);
    const u8 *const *labels = (options->difficulty == GAME_DIFF_HARD) ? sChallengeLabelsHard : sChallengeLabelsNormal;

    FillWindowPixelBuffer(WIN_OPTIONS, PIXEL_FILL(1));
    for (i = 0; i < count; i++)
        AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, labels[i], 8, (i * 16) + 1, TEXT_SKIP_DRAW, NULL);

    DrawDifficulty(0, options->difficulty, selection == 0, difficultyLocked);

    if (options->difficulty == GAME_DIFF_HARD)
    {
        DrawOnOff(16, options->gymGimmicksEnabled, selection == 1);
    }
    else
    {
        DrawOnOff(16, options->evsEnabled, selection == 1);
        DrawOnOff(32, options->levelCapsEnabled, selection == 2);
        DrawOnOff(48, options->doubleExpEnabled, selection == 3);
        DrawOnOff(64, options->gymGimmicksEnabled, selection == 4);
        DrawTrainerIvMode(80, options->trainerIvMode, selection == 5);
        DrawOnOff(96, options->infiniteMoney, selection == 6);
        DrawOnOff(112, options->infiniteRareCandy, selection == 7);
    }

    CopyWindowToVram(WIN_OPTIONS, COPYWIN_FULL);
}

static u8 ToggleBinary(u8 value)
{
    return value ? GAME_OPTION_OFF : GAME_OPTION_ON;
}

const u8 *ChallengeOptionMenu_GetHeaderText(void)
{
    return gText_ChallengeHeader;
}

const u8 *ChallengeOptionMenu_GetStandardPageHintText(void)
{
    return gText_ChallengeLrHint;
}

void ChallengeOptionMenu_ApplyLeftRight(struct GameOptions *options, u8 selection, bool8 difficultyLocked, bool8 goRight)
{
    u8 count = ChallengeOptionMenu_GetItemCount(options);

    if (selection >= count - 1)
        return;

    switch (selection)
    {
    case 0:
        if (!difficultyLocked)
            options->difficulty ^= 1;
        break;
    case 5:
        if (options->difficulty == GAME_DIFF_NORMAL)
        {
            if (goRight)
                options->trainerIvMode = (options->trainerIvMode + 1) % 3;
            else
                options->trainerIvMode = (options->trainerIvMode + 2) % 3;
        }
        break;
    default:
        if (options->difficulty == GAME_DIFF_HARD)
        {
            if (selection == 1)
                options->gymGimmicksEnabled = ToggleBinary(options->gymGimmicksEnabled);
        }
        else if (selection >= 1 && selection <= 7 && selection != 5)
        {
            switch (selection)
            {
            case 1:
                options->evsEnabled = ToggleBinary(options->evsEnabled);
                break;
            case 2:
                options->levelCapsEnabled = ToggleBinary(options->levelCapsEnabled);
                break;
            case 3:
                options->doubleExpEnabled = ToggleBinary(options->doubleExpEnabled);
                break;
            case 4:
                options->gymGimmicksEnabled = ToggleBinary(options->gymGimmicksEnabled);
                break;
            case 6:
                options->infiniteMoney = ToggleBinary(options->infiniteMoney);
                break;
            case 7:
                options->infiniteRareCandy = ToggleBinary(options->infiniteRareCandy);
                break;
            }
        }
        break;
    }
}
