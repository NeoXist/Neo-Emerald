#include "global.h"
#include "game_documents.h"
#include "game_documents_config.h"
#include "bg.h"
#include "gpu_regs.h"
#include "item.h"
#include "list_menu.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/characters.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

#include "data/game_documents_entries.h"

#define GAME_DOCS_MAX_LIST_ITEMS 64
#define GAME_DOCS_LIST_MAX_SHOWN  8

#define WIN_HEADER 0
#define WIN_LIST   1
#define WIN_DETAIL 2

enum GameDocsScreen
{
    DOCS_SCREEN_CATEGORIES,
    DOCS_SCREEN_ENTRIES,
    DOCS_SCREEN_DETAIL,
};

#define tScreen       data[0]
#define tCategory     data[1]
#define tListTaskId   data[2]
#define tScrollOffset data[3]
#define tListCount    data[4]
#define tEntryIndex   data[5]
#define tHasListMenu  data[6]
#define tFilterLetter data[7]
#define tSearchMode   data[8]
#define tRealCategory data[9]
#define tRealEntry    data[10]

static EWRAM_DATA struct ListMenuItem sGameDocsListItems[GAME_DOCS_MAX_LIST_ITEMS];
static EWRAM_DATA u8 sGameDocsSearchLabels[GAME_DOCS_MAX_LIST_ITEMS][28];
static EWRAM_DATA u8 sGameDocsSearchCategoryMap[GAME_DOCS_MAX_LIST_ITEMS];
static EWRAM_DATA u8 sGameDocsSearchEntryMap[GAME_DOCS_MAX_LIST_ITEMS];
static EWRAM_DATA u8 sGameDocsFilteredCategoryMap[GAME_DOCS_MAX_LIST_ITEMS];
static EWRAM_DATA u8 sGameDocsFilteredEntryMap[GAME_DOCS_MAX_LIST_ITEMS];
static EWRAM_DATA MainCallback sGameDocsExitCallback = NULL;

static const u8 sText_GameDocuments[]        = _("GAME DOCUMENTS");
static const u8 sText_GameDocsVersion[]      = GAME_DOCUMENTS_VERSION;
static const u8 sText_GameDocsPickCategory[] = _("Pick a category.");
static const u8 sText_GameDocsPickEntry[]    = _("Pick an entry to read.");
static const u8 sText_GameDocsScrollHint[]   = _("{UP_ARROW}{DOWN_ARROW} Scroll  {B_BUTTON} Back");
static const u8 sText_GameDocsFilterHint[]   = _("{SELECT_BUTTON} Filter  {B_BUTTON} Back");
static const u8 sText_GameDocsFilterOn[]     = _("Filter: {STR_VAR_1}");
static const u8 sText_GameDocsFilterAll[]    = _("Filter: ALL");

static const u8 *const sGameDocsHeaderHints[] =
{
    [DOCS_SCREEN_CATEGORIES] = sText_GameDocsPickCategory,
    [DOCS_SCREEN_ENTRIES]    = sText_GameDocsPickEntry,
    [DOCS_SCREEN_DETAIL]     = sText_GameDocsScrollHint,
};

static const struct WindowTemplate sGameDocsWindowTemplates[] =
{
    [WIN_HEADER] = {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 1,
        .width = 26,
        .height = 4,
        .paletteNum = 1,
        .baseBlock = 2
    },
    [WIN_LIST] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 5,
        .width = 26,
        .height = 14,
        .paletteNum = 1,
        .baseBlock = 0x36
    },
    [WIN_DETAIL] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 5,
        .width = 26,
        .height = 14,
        .paletteNum = 1,
        .baseBlock = 0x36
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sGameDocsBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 0,
        .charBaseIndex = 1,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    }
};

static const u16 sGameDocsBgPal[] = {RGB(17, 18, 31)};

static void GameDocs_VBlankCB(void);
static void GameDocs_MainCB(void);
static void Task_GameDocsFadeIn(u8 taskId);
static void Task_GameDocsHandleInput(u8 taskId);
static void Task_GameDocsFadeOut(u8 taskId);
static void GameDocs_DestroyListMenu(u8 taskId);
static void GameDocs_BuildCategoryList(void);
static void GameDocs_BuildEntryList(u8 taskId);
static u16 GameDocs_BuildSearchAllList(void);
static u8 GameDocs_GetEntryFirstLetter(const u8 *title);
static void GameDocs_ApplyEntryFilter(u8 taskId);
static void GameDocs_ResolveSelection(u8 taskId, u16 listIndex, u8 *category, u16 *entryIndex);
static void GameDocs_SetupListMenu(u8 taskId);
static void GameDocs_DrawHeader(u8 taskId);
static void GameDocs_ShowDetail(u8 taskId, u8 category, u16 entryIndex);
static void GameDocs_UpdateDetailScroll(u8 taskId, u8 category, u16 entryIndex);
static u8 GameDocs_GetMaxDetailScroll(const u8 *text);
static void GameDocs_HighlightListItem(u8 index);
static void GameDocs_DrawFilterStatus(u8 taskId);

void GameDocuments_SyncKeyItem(void)
{
    if (!CheckBagHasItem(ITEM_GAME_DOCUMENTS, 1))
        AddBagItem(ITEM_GAME_DOCUMENTS, 1);
}

static void GameDocs_VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void GameDocs_MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void GameDocs_DrawHeader(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    const u8 *entryTitle = NULL;

    if (task->tScreen == DOCS_SCREEN_DETAIL)
        entryTitle = sGameDocumentsCategories[task->tRealCategory].entries[task->tRealEntry].title;

    FillWindowPixelBuffer(WIN_HEADER, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sText_GameDocuments, 8, 1, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sText_GameDocsVersion, 152, 1, TEXT_SKIP_DRAW, NULL);

    if (task->tScreen == DOCS_SCREEN_DETAIL && entryTitle != NULL)
        AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, entryTitle, 8, 17, TEXT_SKIP_DRAW, NULL);
    else if (task->tScreen == DOCS_SCREEN_ENTRIES)
        AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sGameDocumentsCategories[task->tCategory].name, 8, 17, TEXT_SKIP_DRAW, NULL);
    else if (task->tScreen == DOCS_SCREEN_CATEGORIES)
        AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sGameDocsHeaderHints[DOCS_SCREEN_CATEGORIES], 8, 17, TEXT_SKIP_DRAW, NULL);

    if (task->tScreen == DOCS_SCREEN_DETAIL)
        AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sText_GameDocsScrollHint, 8, 33, TEXT_SKIP_DRAW, NULL);
    else if (task->tScreen == DOCS_SCREEN_ENTRIES)
        GameDocs_DrawFilterStatus(taskId);

    CopyWindowToVram(WIN_HEADER, COPYWIN_FULL);
}

static void GameDocs_DrawFilterStatus(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sText_GameDocsFilterHint, 120, 33, TEXT_SKIP_DRAW, NULL);
    if (task->tFilterLetter != 0)
    {
        gStringVar1[0] = task->tFilterLetter;
        gStringVar1[1] = EOS;
        StringExpandPlaceholders(gStringVar4, sText_GameDocsFilterOn);
        AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, gStringVar4, 120, 17, TEXT_SKIP_DRAW, NULL);
    }
    else
    {
        AddTextPrinterParameterized(WIN_HEADER, FONT_NORMAL, sText_GameDocsFilterAll, 120, 17, TEXT_SKIP_DRAW, NULL);
    }
}

static void GameDocs_HighlightListItem(u8 index)
{
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(16, DISPLAY_WIDTH - 16));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(index * 16 + 40, index * 16 + 56));
}

static void GameDocs_BuildCategoryList(void)
{
    u8 i;

    for (i = 0; i < GAME_DOCS_CAT_COUNT; i++)
    {
        sGameDocsListItems[i].name = sGameDocumentsCategories[i].name;
        sGameDocsListItems[i].id = i;
    }
}

static void GameDocs_BuildEntryList(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    task->tSearchMode = (task->tCategory == GAME_DOCS_CAT_SEARCH);
    GameDocs_ApplyEntryFilter(taskId);
}

static u16 GameDocs_BuildSearchAllList(void)
{
    u8 cat;
    u16 i;
    u16 count = 0;

    for (cat = 0; cat < GAME_DOCS_CAT_SEARCH; cat++)
    {
        const struct GameDocumentsCategoryInfo *info = &sGameDocumentsCategories[cat];

        for (i = 0; i < info->count; i++)
        {
            if (count >= GAME_DOCS_MAX_LIST_ITEMS)
                return count;

            StringCopy(sGameDocsSearchLabels[count], info->name);
            StringAppend(sGameDocsSearchLabels[count], (const u8 *)_(": "));
            StringAppend(sGameDocsSearchLabels[count], info->entries[i].title);
            sGameDocsListItems[count].name = sGameDocsSearchLabels[count];
            sGameDocsListItems[count].id = count;
            sGameDocsSearchCategoryMap[count] = cat;
            sGameDocsSearchEntryMap[count] = i;
            count++;
        }
    }

    return count;
}

static u8 GameDocs_GetEntryFirstLetter(const u8 *title)
{
    u8 letter = title[0];

    if (letter >= CHAR_a && letter <= CHAR_z)
        return letter - (CHAR_a - CHAR_A);
    if (letter >= CHAR_A && letter <= CHAR_Z)
        return letter;
    return 0;
}

static void GameDocs_ApplyEntryFilter(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u16 i;
    u16 count = 0;

    if (task->tSearchMode)
    {
        u16 total = GameDocs_BuildSearchAllList();

        for (i = 0; i < total; i++)
        {
            const u8 *title = sGameDocumentsCategories[sGameDocsSearchCategoryMap[i]].entries[sGameDocsSearchEntryMap[i]].title;

            if (task->tFilterLetter == 0 || GameDocs_GetEntryFirstLetter(title) == task->tFilterLetter)
            {
                sGameDocsListItems[count].name = sGameDocsSearchLabels[i];
                sGameDocsListItems[count].id = count;
                sGameDocsFilteredCategoryMap[count] = sGameDocsSearchCategoryMap[i];
                sGameDocsFilteredEntryMap[count] = sGameDocsSearchEntryMap[i];
                count++;
            }
        }
    }
    else
    {
        const struct GameDocumentsCategoryInfo *info = &sGameDocumentsCategories[task->tCategory];

        for (i = 0; i < info->count; i++)
        {
            if (task->tFilterLetter == 0 || GameDocs_GetEntryFirstLetter(info->entries[i].title) == task->tFilterLetter)
            {
                sGameDocsListItems[count].name = info->entries[i].title;
                sGameDocsListItems[count].id = count;
                sGameDocsFilteredCategoryMap[count] = task->tCategory;
                sGameDocsFilteredEntryMap[count] = i;
                count++;
            }
        }
    }

    task->tListCount = count;
}

static void GameDocs_ResolveSelection(u8 taskId, u16 listIndex, u8 *category, u16 *entryIndex)
{
    *category = sGameDocsFilteredCategoryMap[listIndex];
    *entryIndex = sGameDocsFilteredEntryMap[listIndex];
}

static void GameDocs_SetupListMenuTemplate(u8 totalItems, u8 maxShown, u8 windowId)
{
    gMultiuseListMenuTemplate.items = sGameDocsListItems;
    gMultiuseListMenuTemplate.totalItems = totalItems;
    gMultiuseListMenuTemplate.windowId = windowId;
    gMultiuseListMenuTemplate.header_X = 0;
    gMultiuseListMenuTemplate.item_X = 8;
    gMultiuseListMenuTemplate.cursor_X = 0;
    gMultiuseListMenuTemplate.upText_Y = 1;
    gMultiuseListMenuTemplate.cursorPal = 2;
    gMultiuseListMenuTemplate.fillValue = 1;
    gMultiuseListMenuTemplate.cursorShadowPal = 3;
    gMultiuseListMenuTemplate.lettersSpacing = 1;
    gMultiuseListMenuTemplate.itemVerticalPadding = 0;
    gMultiuseListMenuTemplate.maxShowed = maxShown;
    gMultiuseListMenuTemplate.fontId = FONT_NORMAL;
    gMultiuseListMenuTemplate.cursorKind = CURSOR_BLACK_ARROW;
    gMultiuseListMenuTemplate.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    gMultiuseListMenuTemplate.moveCursorFunc = NULL;
}

static u8 GameDocs_GetListMaxShown(u8 totalItems)
{
    if (totalItems > GAME_DOCS_LIST_MAX_SHOWN)
        return GAME_DOCS_LIST_MAX_SHOWN;
    return totalItems;
}

static void GameDocs_SetupListMenu(u8 taskId)
{
    u8 totalItems = gTasks[taskId].tListCount;
    u8 maxShown;

    if (totalItems == 0)
        totalItems = 1;

    maxShown = GameDocs_GetListMaxShown(totalItems);
    if (maxShown == 0)
        maxShown = 1;

    GameDocs_SetupListMenuTemplate(totalItems, maxShown, WIN_LIST);
    FillWindowPixelBuffer(WIN_LIST, PIXEL_FILL(1));
    gTasks[taskId].tListTaskId = ListMenuInit(&gMultiuseListMenuTemplate, 0, 0);
    gTasks[taskId].tHasListMenu = TRUE;
    GameDocs_HighlightListItem(0);
    CopyWindowToVram(WIN_LIST, COPYWIN_FULL);
}

static void GameDocs_DestroyListMenu(u8 taskId)
{
    if (gTasks[taskId].tHasListMenu)
    {
        DestroyListMenuTask(gTasks[taskId].tListTaskId, NULL, NULL);
        gTasks[taskId].tHasListMenu = FALSE;
    }
}

static u16 GameDocs_MeasureTextHeight(const u8 *text, u8 charsPerLine)
{
    u16 lines = 1;
    u16 lineWidth = 0;

    while (*text != EOS)
    {
        if (*text == CHAR_NEWLINE)
        {
            lines++;
            lineWidth = 0;
        }
        else
        {
            lineWidth++;
            if (lineWidth >= charsPerLine)
            {
                lines++;
                lineWidth = 0;
            }
        }
        text++;
    }

    return lines * 16;
}

static u8 GameDocs_GetMaxDetailScroll(const u8 *text)
{
    u16 textHeight = GameDocs_MeasureTextHeight(text, 26);
    u16 windowHeight = (14 * 8) - 16;

    if (textHeight <= windowHeight)
        return 0;
    return textHeight - windowHeight;
}

static void GameDocs_ShowDetail(u8 taskId, u8 category, u16 entryIndex)
{
    const struct GameDocumentsEntry *entry = &sGameDocumentsCategories[category].entries[entryIndex];
    struct Task *task = &gTasks[taskId];

    task->tRealCategory = category;
    task->tRealEntry = entryIndex;
    task->tScrollOffset = 0;
    FillWindowPixelBuffer(WIN_DETAIL, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_DETAIL, FONT_NORMAL, entry->description, 8, 8, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_DETAIL, COPYWIN_FULL);
    task->tScreen = DOCS_SCREEN_DETAIL;
    GameDocs_DrawHeader(taskId);
}

static void GameDocs_UpdateDetailScroll(u8 taskId, u8 category, u16 entryIndex)
{
    const struct GameDocumentsEntry *entry = &sGameDocumentsCategories[category].entries[entryIndex];

    FillWindowPixelBuffer(WIN_DETAIL, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_DETAIL, FONT_NORMAL, entry->description, 8, 8 - gTasks[taskId].tScrollOffset, TEXT_SKIP_DRAW, NULL);
    CopyWindowToVram(WIN_DETAIL, COPYWIN_FULL);
}

static void GameDocs_RefreshEntryList(u8 taskId)
{
    GameDocs_DestroyListMenu(taskId);
    GameDocs_BuildEntryList(taskId);
    GameDocs_SetupListMenu(taskId);
    GameDocs_DrawHeader(taskId);
}

static void GameDocs_ToggleFilterFromSelection(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u16 scroll;
    u16 row;
    u16 listIndex;
    u8 category;
    u16 entryIndex;
    u8 letter;
    const u8 *title;

    ListMenuGetScrollAndRow(task->tListTaskId, &scroll, &row);
    listIndex = scroll + row;
    if (listIndex >= task->tListCount)
        return;

    GameDocs_ResolveSelection(taskId, listIndex, &category, &entryIndex);
    title = sGameDocumentsCategories[category].entries[entryIndex].title;
    letter = GameDocs_GetEntryFirstLetter(title);

    if (letter == 0)
        return;

    if (task->tFilterLetter == letter)
        task->tFilterLetter = 0;
    else
        task->tFilterLetter = letter;

    GameDocs_RefreshEntryList(taskId);
    PlaySE(SE_SELECT);
}

static void Task_GameDocsHandleInput(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tScreen)
    {
    case DOCS_SCREEN_CATEGORIES:
    case DOCS_SCREEN_ENTRIES:
    {
        s32 input;
        u16 scroll;
        u16 row;

        if (task->tScreen == DOCS_SCREEN_ENTRIES && JOY_NEW(SELECT_BUTTON))
        {
            GameDocs_ToggleFilterFromSelection(taskId);
            break;
        }

        input = ListMenu_ProcessInput(task->tListTaskId);
        ListMenuGetScrollAndRow(task->tListTaskId, &scroll, &row);
        GameDocs_HighlightListItem(row);

        if (input == LIST_CANCEL)
        {
            if (task->tScreen == DOCS_SCREEN_CATEGORIES)
            {
                task->func = Task_GameDocsFadeOut;
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            }
            else
            {
                task->tFilterLetter = 0;
                task->tSearchMode = FALSE;
                task->tScreen = DOCS_SCREEN_CATEGORIES;
                task->tListCount = GAME_DOCS_CAT_COUNT;
                GameDocs_BuildCategoryList();
                ClearWindowTilemap(WIN_DETAIL);
                PutWindowTilemap(WIN_LIST);
                DrawStdFrameWithCustomTileAndPalette(WIN_LIST, FALSE, 0x1A2, 0xE);
                GameDocs_DestroyListMenu(taskId);
                GameDocs_SetupListMenu(taskId);
                GameDocs_DrawHeader(taskId);
            }
            PlaySE(SE_SELECT);
        }
        else if (input != LIST_NOTHING_CHOSEN)
        {
            if (task->tScreen == DOCS_SCREEN_CATEGORIES)
            {
                task->tCategory = (u8)input;
                task->tFilterLetter = 0;
                task->tScreen = DOCS_SCREEN_ENTRIES;
                ClearWindowTilemap(WIN_DETAIL);
                PutWindowTilemap(WIN_LIST);
                DrawStdFrameWithCustomTileAndPalette(WIN_LIST, FALSE, 0x1A2, 0xE);
                GameDocs_RefreshEntryList(taskId);
            }
            else
            {
                u8 category;
                u16 entryIndex;

                GameDocs_ResolveSelection(taskId, (u16)input, &category, &entryIndex);
                GameDocs_DestroyListMenu(taskId);
                ClearWindowTilemap(WIN_LIST);
                PutWindowTilemap(WIN_DETAIL);
                DrawStdFrameWithCustomTileAndPalette(WIN_DETAIL, FALSE, 0x1A2, 0xE);
                task->tEntryIndex = entryIndex;
                GameDocs_ShowDetail(taskId, category, entryIndex);
            }
            PlaySE(SE_SELECT);
        }
        break;
    }
    case DOCS_SCREEN_DETAIL:
    {
        u8 category = task->tRealCategory;
        u16 entryIndex = task->tRealEntry;
        u8 maxScroll = GameDocs_GetMaxDetailScroll(sGameDocumentsCategories[category].entries[entryIndex].description);

        if (JOY_REPEAT(DPAD_DOWN) && task->tScrollOffset < maxScroll)
        {
            task->tScrollOffset += 8;
            if (task->tScrollOffset > maxScroll)
                task->tScrollOffset = maxScroll;
            GameDocs_UpdateDetailScroll(taskId, category, entryIndex);
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_UP) && task->tScrollOffset > 0)
        {
            if (task->tScrollOffset >= 8)
                task->tScrollOffset -= 8;
            else
                task->tScrollOffset = 0;
            GameDocs_UpdateDetailScroll(taskId, category, entryIndex);
            PlaySE(SE_SELECT);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            task->tScreen = DOCS_SCREEN_ENTRIES;
            ClearWindowTilemap(WIN_DETAIL);
            PutWindowTilemap(WIN_LIST);
            DrawStdFrameWithCustomTileAndPalette(WIN_LIST, FALSE, 0x1A2, 0xE);
            GameDocs_RefreshEntryList(taskId);
            PlaySE(SE_SELECT);
        }
        break;
    }
    }
}

static void Task_GameDocsFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_GameDocsHandleInput;
}

static void Task_GameDocsFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        GameDocs_DestroyListMenu(taskId);
        FreeAllWindowBuffers();
        SetMainCallback2(sGameDocsExitCallback);
        DestroyTask(taskId);
    }
}

void CB2_InitGameDocuments(MainCallback exitCallback)
{
    u8 taskId;

    switch (gMain.state)
    {
    default:
    case 0:
        SetVBlankCallback(NULL);
        gMain.state++;
        break;
    case 1:
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sGameDocsBgTemplates, ARRAY_COUNT(sGameDocsBgTemplates));
        InitWindows(sGameDocsWindowTemplates);
        DeactivateAllTextPrinters();
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDY, 4);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        LoadBgTiles(1, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, 0x1A2);
        gMain.state++;
        break;
    case 4:
        LoadPalette(sGameDocsBgPal, BG_PLTT_ID(0), sizeof(sGameDocsBgPal));
        LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(7), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 5:
        sGameDocsExitCallback = exitCallback;
        ClearWindowTilemap(WIN_DETAIL);
        PutWindowTilemap(WIN_HEADER);
        PutWindowTilemap(WIN_LIST);
        DrawStdFrameWithCustomTileAndPalette(WIN_LIST, FALSE, 0x1A2, 0xE);
        DrawStdFrameWithCustomTileAndPalette(WIN_HEADER, FALSE, 0x1A2, 0xE);
        taskId = CreateTask(Task_GameDocsFadeIn, 0);
        gTasks[taskId].tScreen = DOCS_SCREEN_CATEGORIES;
        gTasks[taskId].tCategory = 0;
        gTasks[taskId].tHasListMenu = FALSE;
        gTasks[taskId].tScrollOffset = 0;
        gTasks[taskId].tFilterLetter = 0;
        gTasks[taskId].tSearchMode = FALSE;
        gTasks[taskId].tListCount = GAME_DOCS_CAT_COUNT;
        GameDocs_BuildCategoryList();
        GameDocs_DrawHeader(taskId);
        GameDocs_SetupListMenu(taskId);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(GameDocs_VBlankCB);
        SetMainCallback2(GameDocs_MainCB);
        gMain.state = 0;
        return;
    }
}
