#include "common.h"
#include "game.h"
#include "gamestate.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "gf_curve.h"
#include "numstr.h"
#include "menu_tint.h"
#include "card.h"
#include "menugf.h"
#include "ui/font.h"
#include "ui/sprite.h"
#include "ui/text.h"
#include "psxsdk/libgte.h"
#include "ui/display.h"
#include "ui/icon.h"

void *func_801E6A8C(void *, void *, s32, s32, s32);
#define GF_UNK_11 11
#define GF_UNK_32 32
#define GF_UNK_100 100
#define GF_ABILITY_TYPE_1 1

enum {
    GF_ARROW_FLAG_01 = 0x01,
    GF_ARROW_FLAG_02 = 0x02,
};

typedef struct {
    /** 0x00 */ u8 pad00[40];
    /** 0x28 */ u16 unk28;
    /** 0x2A */ u8 pad2A[7];
    /** 0x31 */ u8 unk31;
    /** 0x32 */ u8 pad32[4];
    /** 0x36 */ u8 unk36;
    /** 0x37 */ u8 unk37;
} GfMenuContext;

extern AbilityListEntry D_801E7DD4[22];
extern s32 D_801E7E84;

void *func_801E6E3C(GfMenuContext *ctx, void *ot, void *prim, s32 x, s32 y, s32 arg5);
void *func_801E7480(GfMenuContext *unused, void *ot, void *prim, s32 x, s32 y, s32 arg5);

static void *func_801E70A8(void *ot, void *prim, s32 arg2, s32 arg3, s32 arg4);
static void *func_801E733C(GfMenuContext *ctx, void *ot, void *prim, s32 arg3, s32 arg4);
static void *func_801E77B4(GfMenuContext *ctx, void *ot, void *prim, s32 x, s32 y, s32 arg5);

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E5800);

/**
 * @brief Display a GF stat value from a lookup table.
 *
 * Copies 8 halfwords from D_801E7DD0 into a local buffer, indexes
 * by @p a1 to get a base value, adds 0x32, and renders via
 * DrawMenuHandPointer at position (a0, 0) with width 0xD.
 *
 * @param a0 Render context pointer.
 * @param a1 Index into the stat table (0-7).
 */
void func_801E58C8(u8 *a0, s32 a1) {
    s16 buf[32];
    func_801F5984(D_801E7DD0, buf, 8);
    DrawMenuHandPointer(a0, 0, buf[a1] + 0x32, 0xD);
}

/**
 * @brief Render a GF ability icon at a grid position.
 *
 * Computes screen coordinates from a linear index @p a0 using an
 * 8-column grid layout: column = a0 % 8 (x = col * 40 + 0x24),
 * row = a0 / 8 (y = row * 72 + 0x46). Calls func_801F0994 to draw.
 *
 * @param a0 Linear index into the ability grid.
 */
INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E592C);

/**
 * @brief Configure GF ability display by looking up base and alternate addresses.
 *
 * Calls getMenuString(0x79) for a base lookup, passes the result with @p a1
 * to CopyString. Then calls getMagicNamePtr on @p a0+0x40 for an alternate
 * lookup, passing that result with @p a1 to AppendString.
 *
 * @param a1 Destination or context pointer for ability storage.
 */
void func_801E5988(s32 a0, u8 *a1) {
    u8 *val;
    val = getMenuString(0x79);
    CopyString(a1, val);
    val = getMagicNamePtr(a0 + 0x40);
    AppendString(a1, val);
}

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E59E0);

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E5A60);

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E6884);

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E69B0);

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E6A8C);

/**
 * @brief Configure GF ability list display and register callback.
 *
 * Sets up g_menuDisplayCfg display config with icon 0x55, dimensions 0x144 x 0x1A,
 * scroll enabled, and page mode. Reads total item count from offset 0x28
 * and data pointer from offset 0x20. Registers func_801E6A8C as callback.
 *
 * @param a0 Source data structure.
 * @param a1 First callback parameter.
 * @param a2 Second callback parameter.
 * @param a3 X position for display config.
 * @param arg4 Y position for display config.
 */
void func_801E6B3C(u8 *a0, void *a1, void *a2, s32 a3, s32 arg4) {
    u8 *cfg = &g_menuDisplayCfg;

    *(u8 *)(cfg + 0x10) = 0x55;
    *(u8 *)(cfg + 0x11) = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = a3;
    *(s16 *)(cfg + 0x04) = 0x144;
    *(s16 *)(cfg + 0x06) = 0x1A;
    *(u8 *)(cfg + 0x13) = 1;
    *(u8 *)(cfg + 0x16) = 0;
    *(u8 *)(cfg + 0x17) = 1;
    *(s16 *)(cfg + 0x02) = arg4;
    *(s16 *)(cfg + 0x14) = *(u16 *)(a0 + 0x28);
    *(s32 *)(cfg + 0x20) = (s32)(a0 + 0x20);
    func_801EFBB4(a1, a2, func_801E6A8C);
}

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E6BB8);

/**
 * @brief Set up GF summary display with icon and border rendering.
 *
 * Calls getGfAvailabilityMask to get a status value, then passes it along with
 * position constants to func_801E69B0 for rendering. Configures g_menuDisplayCfg
 * with icon 0x50, position (0x18, 0x38), dimensions (0x150 x 0xA0), and
 * calls DrawMenuWindow for final display.
 *
 * @param a0 GF context pointer.
 * @param a1 Render context.
 */
void func_801E6C84(s32 a0, s32 a1) {
    s32 ctx = a0;
    s32 renderCtx = a1;
    s32 result;
    u8 *cfg;

    result = getGfAvailabilityMask() & 0xFFFF;
    result = func_801E69B0(ctx, renderCtx, 0x18, 0x38, result);
    cfg = &g_menuDisplayCfg;
    *(u8 *)(cfg + 0x10) = 0x50;
    *(u8 *)(cfg + 0x11) = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = 24;
    *(s16 *)(cfg + 0x02) = 0x38;
    *(s16 *)(cfg + 0x04) = 0x150;
    *(s16 *)(cfg + 0x06) = 0xA0;
    DrawMenuWindow(ctx, result, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * @brief Render a GF ability entry with conditional highlight.
 *
 * Tests a bit in the g_gameState ability table at offset 0x4E8, indexed by
 * @p arg4 (stride 152) and shifted by @p arg6. If the bit is set, renders
 * a highlighted entry via drawIcon; otherwise skips. Then renders the
 * ability name and icon via func_801F0FEC and func_801F4EA8.
 *
 * @param arg4  GF index (stride 152 into g_gameState)
 * @param arg6  Bit shift amount for ability flag test
 * @param arg7  Icon type (u16)
 * @param arg8  Extra parameter for func_801F0FEC
 */
void func_801E6D20(void *ot, void *prim, s32 x, s32 y, s32 arg4, volatile u32 charId, s32 arg6, u16 arg7, s32 arg8) {
    int new_var5;
    s32 new_var;
    s32 new_var4;
    unsigned char new_var3;
    s32 base;
    s32 new_var2;
    void *ret;
    s32 result;

    new_var = charId;
    ret = getCharName(new_var);
    new_var3 = 2;
    new_var5 = 0x4E8;
    base = (s32)&g_gameState;
    new_var2 = arg4;

    if (((*((u16 *)((base + ((2 * new_var2) * 76)) + new_var5))) >> arg6) & 1) {
        new_var4 = g_menuTint[MENU_TINT_NORMAL];
        result = (new_var2 = new_var4);
        prim = drawIcon(ot, prim, ICON_JUNCTION_MARK, x - 10, y, result);
    }

    arg4 = x;
    do { new_var2 = arg4; } while (0);
    arg6 = y;
    new_var4 = arg6;
    result = func_801F0FEC(ot, prim, arg4, arg6, ret, arg8);
    func_801F4EA8(ot, ret = result, new_var2 + 108, new_var4 + new_var3, arg7);
}

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E6E3C);

static void *func_801E70A8(void *ot, void *prim, s32 arg2, s32 arg3, s32 arg4) {
    u8 buffer[16];
    u8 text[16];
    u8 slash[2];
    s32 digitBase;
    s32 index;
    AbilityListEntry *entry;
    MenuDisplayConfig *cfg;
    s32 x;
    s32 y;
    s32 iconX;
    s32 iconY;
    s32 color;
    u8 *name;

    slash[0] = getMenuString(11)[18];
    slash[1] = 0;
    digitBase = getMenuString(11)[1];
    getMenuString(11);
    cfg = &g_menuDisplayCfg;
    index = arg2 * GF_UNK_11 + arg3;
    entry = &D_801E7DD4[index];
    if (index < D_801E7E84) {
        x = cfg->windowBackgroundRect.x + arg4;
        y = cfg->windowBackgroundRect.y + arg3 * 13;
        if (entry->slotIndex == cfg->itemId) {
            iconX = x + 7;
            iconY = y + 9;
            prim = drawIcon(ot, prim, ICON_BIG_ARROW_RIGHT, iconX, iconY, g_menuTint[MENU_TINT_NORMAL]);
        }
        iconX = x + 34;
        iconY = y + 10;
        prim = drawIcon(ot, prim, ICON_ABILITY_JUNCTION + entry->category, x + 19, y + 8, g_menuTint[MENU_TINT_NORMAL]);
        name = getAbilityName(entry->slotIndex);
        color = entry->type == GF_ABILITY_TYPE_1 ? DIALOG_COLOR_GRAY : DIALOG_COLOR_WHITE;
        prim = func_801F0FEC(ot, prim, iconX, iconY, name, color);
        if (entry->type == GF_ABILITY_TYPE_1) {
            intToDecStringShort(entry->gsValue, buffer, digitBase);
            replaceLeadingZeros(buffer, 4, digitBase, getMenuString(11)[0]);
            CopyString(text, &buffer[2]);
            AppendString(text, slash);
            intToDecStringShort(entry->gfDataValue, buffer, digitBase);
            replaceLeadingZeros(buffer, 4, digitBase, getMenuString(11)[0]);
            AppendString(text, &buffer[2]);
            prim = func_8002C56C(ot, prim, x + 152, y + 14, text, color);
        } else {
            iconX = x + 148;
            iconY = y + 12;
            prim = drawIcon(ot, prim, ICON_COMPLETE, iconX, iconY, g_menuTint[MENU_TINT_NORMAL]);
        }
    }
    return prim;
}

static void *func_801E733C(GfMenuContext *ctx, void *ot, void *prim, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    cfg->iconType = ICON_ABILITY;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3 + 144;
    cfg->windowBackgroundRect.y = arg4 + 56;
    cfg->windowBackgroundRect.w = 216;
    cfg->windowBackgroundRect.h = 160;
    cfg->columnCount = GF_UNK_11;
    cfg->pageStart = ctx->unk36;
    cfg->pageEnd = ctx->unk37;
    cfg->scrollOffset = ctx->unk28;
    cfg->itemId = g_gameState.gfs[ctx->unk31].learning;

    if (D_801E7E84 > GF_UNK_11) {
        prim = func_801F5F30(ot, prim, cfg->windowBackgroundRect.x + 40, cfg->windowBackgroundRect.y,
                            g_menuTint[MENU_TINT_NORMAL], ctx->unk36);
        prim = func_801F5F60(ot, prim, g_menuTint[MENU_TINT_NORMAL], ctx->unk36 == 0 ? GF_ARROW_FLAG_02 : GF_ARROW_FLAG_01);
    }
    return func_801EFBB4(ot, prim, func_801E70A8);
}

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E7480);

static void *func_801E77B4(GfMenuContext *ctx, void *ot, void *prim, s32 x, s32 y, s32 arg5) {
    BattleGfEntry *gf = &g_battleChars.gfs[arg5];
    s32 color;
    s32 x2;
    s32 y2;
    s32 nextExp;

    color = func_801F3FB4(func_801F2240(arg5));
    x2 = x + 40;
    y2 = y + 57;
    prim = DrawPortrait(ot, prim, arg5 + GF_UNK_32, x2, y2, g_menuTint[MENU_TINT_NORMAL]);
    x2 = x + 79;
    prim = func_801F3994(getMagicNamePtr(arg5 + BATTLE_GF_ID_BASE), ot, prim, x2, y2, color);
    y2 = y + 75;
    prim = func_801F3ABC(gf->level, ot, prim, x2, y2, color);
    y2 = y + 93;
    prim = func_801F3CE0(gf->hp, gf->maxHp, ot, prim, x2, y2, color);
    x2 = x + 32;
    y2 = y + 124;
    nextExp = gf->level < GF_UNK_100 ? evalAbilityCurve(arg5, gf->level) - gf->exp : 0;
    prim = func_801F3DE4(gf->exp, nextExp, ot, prim, x2, y2, DIALOG_COLOR_WHITE);
    x2 = x + 210;
    y2 = y + 59;
    prim = func_801E6E3C(ctx, ot, prim, x2, y2, arg5);
    x2 = x + 32;
    y2 = y + 170;
    return func_801E7480(ctx, ot, prim, x2, y2, arg5);
}

INCLUDE_ASM("asm/ovl/menugf/nonmatchings/menugf", func_801E7988);

/**
 * @brief Initialize GF menu overlay and register callbacks.
 *
 * Registers func_801E5A60 as the update callback and func_801E7988 as
 * the render callback via func_801F179C. Calls func_801F0948(0) to
 * initialize shared state. If registration succeeds, clears all menu
 * context fields (positions, flags, scroll state), loads the current
 * GF's data via getGfAvailabilityMask/popcount, and enters the update
 * callback.
 */
void func_801E7C20(s32 unused) {
    s32 ctx;

    ctx = func_801F179C((s32)func_801E5A60, (s32)func_801E7988);
    func_801F0948(0);
    if (ctx != 0) {
        *(u8 *)(ctx + 0x30) = 0;
        *(u8 *)(ctx + 0x31) = 0;
        *(u8 *)(ctx + 0x36) = 0;
        *(u8 *)(ctx + 0x37) = 0;
        *(s16 *)(ctx + 0x28) = 0;
        *(u8 *)(ctx + 0x35) = 0;
        *(s32 *)(ctx + 0x20) = 0;
        *(s32 *)(ctx + 0x24) = 0;
        *(s16 *)(ctx + 0x2A) = 0;
        *(u8 *)(ctx + 0x34) = 0;
        *(s16 *)(ctx + 0x2E) = 0;
        *(u8 *)(ctx + 0x33) = popcount(getGfAvailabilityMask());
        *(u8 *)(ctx + 0x56) = 0;
        *(u8 *)(ctx + 0x57) = 0xFF;
        func_801E5A60(ctx);
    }
}

/**
 * @brief Reset GF menu state and redraw.
 *
 * Calls func_801F1DBC to set menu mode to 4 (GF submenu reset),
 * clears the D_801E7E88 flag, and calls func_801E7C20 to redraw.
 *
 * @param a0 Pointer to GF menu context.
 */
void func_801E7CB8(u8 *a0) {
    func_801F1DBC(4);
    D_801E7E88 = 0;
    func_801E7C20(a0);
}

/**
 * @brief Initialize GF menu state and load resources.
 *
 * Sets menu mode to 4 via func_801F1DBC, enables the D_801E7E88 flag,
 * calls func_801E2ABC for setup, loads resources between 0x801D1000
 * and 0x801CD000 via func_801F1210, and redraws via func_801E7C20.
 *
 * @param a0 Pointer to GF menu context.
 */
void func_801E7CF4(u8 *a0) {
    func_801F1DBC(4);
    D_801E7E88 = 1;
    func_801E2ABC(a0);
    func_801F1210(0x801D1000, 0x801CD000);
    func_801E7C20(a0);
}
