#include "common.h"
#include "ability_list.h"
#include "battle.h"
#include "ui/display.h"
#include "battle_results/number.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "menumain3.h"
#include "character.h"
#include "game.h"
#include "menuext.h"
#include "gamestate.h"
#include "item.h"
#include "overlay.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "render.h"
#include "snd_sfx.h"
#include "ui/icon.h"
#include "ui/text.h"

#define REFINE_WINDOW_OT_INDEX 4

typedef struct {
    /** 0x00 */ u16 unk00;
    /** 0x02 */ u16 unk02;
    /** 0x04 */ u8 unk04;
    /** 0x05 */ u8 unk05;
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
} func_801E59A0_arg1;

typedef struct {
    /** 0x00 */ s32 unk00[4];
    /** 0x10 */ u16 unk10;
    /** 0x12 */ u8 pad12[18];
    /** 0x24 */ func_801E59A0_arg1 *unk24;
    /** 0x28 */ u8 *unk28;
    /** 0x2C */ u8 *unk2C;
    /** 0x30 */ ItemSlot *unk30;
    /** 0x34 */ u8 *unk34;
    /** 0x38 */ s16 unk38;
    /** 0x3A */ s16 unk3A;
    /** 0x3C */ s16 unk3C;
    /** 0x3E */ s16 unk3E;
    /** 0x40 */ s16 unk40;
    /** 0x42 */ u8 unk42;
    /** 0x43 */ u8 unk43;
    /** 0x44 */ u8 pad44;
    /** 0x45 */ u8 unk45;
    /** 0x46 */ u8 unk46;
    /** 0x47 */ u8 unk47;
    /** 0x48 */ u8 charIdx; // Character index into g_gameState.chars.
    /** 0x49 */ u8 unk49;
    /** 0x4A */ u8 unk4A;
    /** 0x4B */ u8 magicId; // Magic id (input to getMagicNamePtr).
    /** 0x4C */ u8 unk4C;
    /** 0x4D */ u8 unk4D;
    /** 0x4E */ s8 unk4E;
    /** 0x4F */ s8 refineCount;
    /** 0x50 */ s8 unk50;
    /** 0x51 */ u8 unk51;
    /** 0x52 */ u8 unk52;
    /** 0x53 */ u8 state; // Render state (0xFF = inactive).
} ExtMenuCtx;

extern u8 D_801E8C10[];
extern u8 D_801E8C20[];
extern u8 D_801E8D00[];
extern u8 D_801E8D80[];
extern u8 D_801E9600[];
u8 *func_801E5C08(ExtMenuCtx *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_801E64B4(ExtMenuCtx *arg0);
void *func_801E7D88(void *, void *, s32, s32, s32);
void *func_801E8058(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);

static s32 func_801E5880(s32 arg0);
static u8 *func_801E595C(u8 *arg0);
static u8 *func_801E59A0(s32 arg0, func_801E59A0_arg1 *arg1);
static u8 *func_801E5A1C(s32 arg0, func_801E59A0_arg1 *arg1);
static u8 *func_801E5A88(void);
static void func_801E5A94(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2);
static u8 *func_801E5AF8(s32 arg0, func_801E59A0_arg1 *arg1);
static s32 func_801E5B88(s32 arg0, func_801E59A0_arg1 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
static void func_801E5CF8(s32 arg0, s32 arg1);
static void func_801E5E20(ExtMenuCtx *arg0);
static void func_801E5E88(ExtMenuCtx *arg0);
static void func_801E5EF0(ExtMenuCtx *a0);
static void *func_801E7C9C(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
static s32 func_801E60C4(s32 card);
static void func_801E6114(ItemSlot *arg0, s32 arg1, s32 arg2);
static s32 func_801E61B4(ExtMenuCtx *arg0);
static s32 func_801E6338(s32 arg0, s32 arg1);
static s32 func_801E63F4(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2);
static s32 func_801E6458(ExtMenuCtx *arg0, s32 arg1, s32 arg2);
static void func_801E6748(ExtMenuCtx *ctx);
static void *func_801E81C8(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5);
static void *func_801E82B4(ExtMenuCtx *arg0, u32 *ot, void *arg2, s32 arg3, s32 arg4);

/**
 * @brief Clear 8 bytes of extension state at D_801E8C10.
 *
 * Iterates backwards from index 7 to 0, setting each byte to zero.
 */
void func_801E5800(void) {
    s32 i = 7;
    s32 base = (s32)D_801E8C10;
    u8 *ptr = (u8 *)(base + 7);
top:
    *ptr = 0;
    i--;
    ptr--;
    if (i >= 0) goto top;
}

/**
 * @brief Clear D_801E8C20 array (0x6E entries of 2 bytes each) to zero.
 */
void func_801E5828(s32 a0) {
    s32 i;
    u8 *ptr;

    i = 0;
    ptr = D_801E8C20;

    for (; i < 0x6E; i++) {
        ptr[0] = 0;
        ptr[1] = 0;
        ptr += 2;
    }
}

/** @brief Look up string @p a0 in menu text category 2. */
u8 *func_801E5854(s32 a0) {
    return GetMenuText(1, 2, a0, 0);
}

static s32 func_801E5880(s32 arg0) {
    AbilityListEntry entries[22];
    s32 maxLevel = 0;
    s32 i;

    for (i = 0; i < GF_COUNT; i++) {
        if (g_gameState.gfs[i].exists & GF_EXISTS) {
            s32 remaining = func_800369CC(i, entries, 0);
            AbilityListEntry *entry;

            for (entry = entries; remaining > 0; remaining--, entry++) {
                if (entry->slotIndex == arg0 && maxLevel < g_battleChars.gfs[i].level) {
                    maxLevel = g_battleChars.gfs[i].level;
                }
            }
        }
    }
    return maxLevel;
}

static u8 *func_801E595C(u8 *arg0) {
    if (arg0 != NULL) {
        CopyString(D_801E8D80, arg0);
        return D_801E8D80;
    }
    return NULL;
}

static u8 *func_801E59A0(s32 arg0, func_801E59A0_arg1 *arg1) {
    s32 id = arg1->unk05;

    switch (arg0) {
    case 2:
        return getMagicNamePtr(id);
    case 0:
    case 1:
    case 3:
        return getItemName(id);
    case 4:
        return func_80023A54(id);
    default:
        return NULL;
    }
}

static u8 *func_801E5A1C(s32 arg0, func_801E59A0_arg1 *arg1) {
    s32 id = arg1->unk07;

    switch (arg0) {
    case 0:
    case 2:
        return getMagicNamePtr(id);
    case 1:
    case 3:
        return getItemName(id);
    case 4:
        return getItemName(id);
    default:
        return NULL;
    }
}

static u8 *func_801E5A88(void) {
    return D_801E9600;
}

static void func_801E5A94(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2) {
    u8 *text = func_801E5A88();

    text += arg1->unk00;
    while (1) {
        s32 ch = *text++;

        if (ch == MSG_NEWLINE) {
            break;
        }
        *arg2++ = ch;
    }
    CopyString(arg2, text);
}

static u8 *func_801E5AF8(s32 arg0, func_801E59A0_arg1 *arg1) {
    u8 *buffer = D_801E8D00;
    u8 *dst = buffer;
    u8 *text = func_801E5A88();

    text += arg1->unk00;
    do {
    } while (*text++ != MSG_NEWLINE);

    while (1) {
        s32 ch = *text++;

        if (ch == MSG_END) {
            break;
        }
        if (ch != MSG_NEWLINE) {
            *dst++ = ch;
        }
    }
    *dst = MSG_END;
    return buffer;
}

static s32 func_801E5B88(s32 arg0, func_801E59A0_arg1 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_801E59A0_arg1 *entry = arg1;
    s32 id = arg3;
    s32 result = 0;
    s32 i;

    if (arg0 == 4) {
        id--;
    }
    for (i = 0; i < arg2; i++, entry++) {
        if (entry->unk05 != id) {
            continue;
        }
        if (arg5 < entry->unk04) {
            result = 0;
        } else if (arg4 < entry->unk06) {
            result = -(i + 1);
        } else {
            result = i + 1;
        }
        break;
    }
    return result;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E5C08);

static void func_801E5CF8(s32 arg0, s32 arg1) {
    s32 row = arg1 % 11;

    row *= 13;
    DrawMenuHandPointer(arg0, 0, 39, row + 65);
}

/**
 * @brief Render GF/summon entry at computed Y position with width 0x26.
 * @param a0 X position parameter
 * @param a1 Row index (multiplied by 13 and offset by 0x42 for Y position)
 */
void func_801E5D60(s32 a0, s32 a1) {
    DrawMenuHandPointer(a0, 0, 0x26, a1 * 13 + 0x42);
}

/**
 * @brief Render GF/summon entry at computed Y position with width 0xC8.
 * @param a0 X position parameter
 * @param a1 Row index (multiplied by 13 and offset by 0x42 for Y position)
 */
void func_801E5D98(s32 a0, s32 a1) {
    DrawMenuHandPointer(a0, 0, 0xC8, a1 * 13 + 0x42);
}

/**
 * @brief Render extension entry at Y position computed from row modulo 4.
 * @param a0 X position parameter
 * @param a1 Row index (modulo 4, multiplied by 13, offset by 0x43 for Y)
 */
void func_801E5DD0(s32 a0, s32 a1) {
    DrawMenuHandPointer(a0, 0, 0xD4, (a1 % 4) * 13 + 0x43);
}

static void func_801E5E20(ExtMenuCtx *arg0) {
    switch (arg0->unk45) {
    case 0:
    case 1:
    case 3:
    case 4:
        func_801E5CF8(0, arg0->unk49);
        break;
    case 2:
        func_801E5D60(0, arg0->unk49);
        break;
    }
}

static void func_801E5E88(ExtMenuCtx *arg0) {
    switch (arg0->unk45) {
    case 0:
    case 1:
    case 3:
    case 4:
        func_801E5CF8(1, arg0->unk49);
        break;
    case 2:
        func_801E5D60(1, arg0->unk49);
        break;
    }
}

/**
 * @brief Dispatches render call based on type byte at offset 0x45
 *
 * Reads a type indicator from the data structure. If type is 0, calls
 * func_801E5D98; if type is 2, calls func_801E5DD0. Both use the byte
 * at offset 0x4A as the row parameter.
 *
 * @param a0 Pointer to data structure
 */
static void func_801E5EF0(ExtMenuCtx *a0) {
    switch (a0->unk45) {
    case 0:
        func_801E5D98(0, a0->unk4A);
        break;
    case 2:
        func_801E5DD0(0, a0->unk4A);
        break;
    }
}

/**
 * @brief Search a 152-byte entry for a matching id, return its value.
 *
 * Computes the entry address as g_gameState.chars[a0].magic, then searches
 * up to 32 byte-pairs for a match with a1. Returns the value byte
 * following the matched id, or 0 if not found.
 *
 * @param a0 Entry index (multiplied by 152 for offset)
 * @param a1 Target id to find
 * @return Value byte after matched id, or 0 if not found
 */
s32 func_801E5F48(s32 a0, s32 a1) {
    u8 *slot = &g_gameState.chars[a0].magic[0].magicId;
    s32 i;

    for (i = 0; i < 32; i++, slot++) {
        s32 id = *slot++;
        
        if (a1 == id) {
            s32 quantity = *slot; 
            if (quantity != 0) {
                return quantity;
            }
        }
    }
    
    return 0;
}

/**
 * @brief Search byte-pair table for matching id, return its value.
 *
 * Iterates through up to 0xC6 byte-pairs. Each pair is (id, value).
 * If a pair's id matches a0, returns the value byte. Returns 0 if
 * no match is found.
 *
 * @param a0 Target id to find
 * @param a1 Pointer to byte-pair table
 * @return Value byte after matched id, or 0 if not found
 */
s32 func_801E5FA8(s32 a0, u8 *a1) {
    s32 i = 0;
top:
    {
        s32 id = a1[0];
        a1++;
        if (a0 != id) goto skip;
        {
            s32 val = a1[0];
            if (val != 0) {
                return val;
            }
        }
    }
skip:
    i++;
    a1++;
    if (i < 0xC6) goto top;
    return 0;
}

/**
 * @brief Build a filtered list of valid extension entries.
 *
 * Iterates through entries 0 to 0x6D, calling GetCardCount for each.
 * If the result is positive, stores the 1-based entry index and the
 * result value as consecutive bytes into D_801E8C20. Returns the count
 * of valid entries found.
 *
 * @return Number of valid entries found.
 */
s32 func_801E5FE8(void) {
    u8 *ptr = D_801E8C20;
    s32 count = 0;
    s32 i = count;

    do {
        s32 result = GetCardCount(i);
        if (result > 0) {
            *ptr = i + 1;
            ptr++;
            *ptr = result;
            ptr++;
            count++;
        }
        i++;
    } while (i < 0x6E);

    return count;
}

/**
 * @brief Compute page count for extension list and store to context.
 *
 * Calls func_801E5828 to set up the extension data, then func_801E5FE8
 * to get the total item count. Computes ceiling division by 11 for page
 * count and stores to offset 0x52. Clamps minimum to 1.
 *
 * @param a0 Extension menu context pointer.
 */
void func_801E6060(u8 *a0) {
    s32 val;
    s32 pages;
    func_801E5828(a0);
    val = func_801E5FE8();
    pages = (val + 10) / 11;
    a0[0x52] = pages;
    if ((u8)pages == 0) {
        a0[0x52] = 1;
    }
}

static s32 func_801E60C4(s32 card) {
    return GetCardCount(card);
}

/** @brief Call addItemToInventory then func_800370AC with same argument. */
void func_801E60E4(s32 a0, s32 a1) {
    addItemToInventory(a0, a1);
    func_800370AC(a0);
}

static void func_801E6114(ItemSlot *arg0, s32 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < ITEM_SLOT_COUNT; i++, arg0++) {
        s32 count = arg0->count;

        if (arg1 == arg0->id) {
            count -= arg2;
            if (count < 0) {
                count = 0;
            }
            if (count == 0) {
                arg0->id = 0;
            }
            arg0->count = count;
            break;
        }
    }
}

/**
 * @brief Advance through extension entries up to a1 times.
 *
 * Calls decrementItem with a0 in a loop up to a1 iterations.
 * Stops early if decrementItem returns a negative value.
 *
 * @param a0 Extension data pointer
 * @param a1 Maximum number of entries to advance
 */
void func_801E6168(s32 a0, s32 a1) {
    while (a1 > 0) {
        if (decrementItem(a0) < 0) {
            break;
        }
        a1--;
    }
}

static s32 func_801E61B4(ExtMenuCtx *arg0) {
    func_801E59A0_arg1 *entry = &arg0->unk24[arg0->unk4D];
    s32 outputCount = entry->unk02;
    s32 inputId = entry->unk05;
    s32 outputId = entry->unk07;
    s32 inputCount = entry->unk06;
    s32 character = arg0->charIdx;
    s32 input;
    s32 output;
    s32 count;

    switch (arg0->unk45) {
    case 0:
        input = func_801E5FA8(inputId, &arg0->unk30->id);
        output = func_801E5F48(character, outputId);
        break;
    // Keep cases 1 and 3 separate to match the original jump table.
    case 1:
        input = func_801E5FA8(inputId, &arg0->unk30->id);
        output = func_801E5FA8(outputId, &arg0->unk30->id);
        break;
    case 2:
        input = func_801E5F48(character, inputId);
        output = func_801E5F48(character, outputId);
        break;
    case 3:
        input = func_801E5FA8(inputId, &arg0->unk30->id);
        output = func_801E5FA8(outputId, &arg0->unk30->id);
        break;
    case 4:
        input = func_801E60C4(inputId);
        output = func_801E5FA8(outputId, arg0->unk34);
        break;
    }
    arg0->unk4E = input;
    arg0->unk50 = output;
    if (output == 100) {
        return 0;
    }
    output = 100 - output;
    if (outputCount == 0) {
        outputCount = 1;
    }
    input /= inputCount;
    output = (output + outputCount - 1) / outputCount;
    count = input;
    if (count >= output) {
        count = output;
    }
    return count;
}

static s32 func_801E6338(s32 arg0, s32 arg1) {
    CharacterData *characters = g_gameState.chars;
    s32 full = 0;
    s32 i;
    s32 j;

    for (i = 0; i < CHARACTER_COUNT; i++) {
        u32 bit = 1;

        if (arg1 & (bit << i)) {
            u32 slots = 0;

            D_801E8C10[i] = 0;
            for (j = 0; j < MAGIC_SLOT_COUNT; j++) {
                s32 id = characters[i].magic[j].magicId;
                s32 count = characters[i].magic[j].quantity;

                if (id != MAGIC_NONE && count != 0) {
                    slots |= bit << j;
                }
                if (arg0 == id && count != 0) {
                    slots = 0;
                    D_801E8C10[i] = characters[i].magic[j].quantity;
                }
            }
            if (slots == 0xFFFFFFFF) {
                D_801E8C10[i] = 0xFF;
                full |= bit << i;
            }
        }
    }
    return full != arg1;
}

static s32 func_801E63F4(s32 arg0, func_801E59A0_arg1 *arg1, u8 *arg2) {
    if (arg0 == 0) {
        return 2;
    }
    if (func_801E5FA8(arg1[ABS(arg0) - 1].unk07, arg2) < 100) {
        return arg0 > 0 ? 0 : 2;
    }
    return 1;
}

static s32 func_801E6458(ExtMenuCtx *arg0, s32 arg1, s32 arg2) {
    s32 index = ABS(arg1) - 1;

    arg0->magicId = arg0->unk24[index].unk07;
    if (func_801E6338(arg0->magicId, arg2) == 0) {
        return 3;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E64B4);

static void func_801E6748(ExtMenuCtx *ctx) {
    u16 *statePtr = &ctx->unk10;
    u16 inputRepeat = g_menuDisplayCfg.inputRepeat;
    u16 inputNew = g_menuDisplayCfg.inputNew;
    u16 state = ctx->unk10;
    s32 page;
    s32 magicRow;
    s32 nextRow;
    s32 previousRow;
    s32 changed;
    s32 listState;
    s32 selectState;
    s32 returnState;
    u8 *field;
    s32 id;
    s32 count;
    u8 *text;
    s32 listPage;
    s32 result;
    s32 status;
    s32 resumeState;
    s32 magicPage;
    s32 slotMagicId;
    s32 entry;
    u8 *slotText;

restart:
    switch (state) {
    case 0:
        ctx->unk3E = ONE;
        ctx->state = 0xFF;
        ctx->unk3C = ctx->unk38 = 0;
        ctx->magicId = MAGIC_NONE;
        *statePtr = 1;
        break;
    case 1:
        *statePtr = 2;
        break;
    case 2:
        if (!pollCdReadStatus()) {
            *statePtr = 3;
        }
        break;
    case 3:
        ctx->unk38 += ONE / 16;
        if (ctx->unk38 >= ONE) {
            ctx->unk38 = ONE;
            *statePtr = 4;
        }
        func_801E5E88(ctx);
        break;
    case 4:
        *statePtr = 5;
    case 5:
        *statePtr = 6;
        func_801E5E88(ctx);
        break;
    case 6:
        func_801E5800();
        switch (ctx->unk45) {
        case 2:
            listState = 8;
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            listState = 10;
            break;
        }
        *statePtr = listState;
        func_801E5E88(ctx);
        break;
    case 7:
        sendSpuCommand(3);
        state = 43;
        goto restart;
    case 8:
        ctx->unk49 = 0;
        *statePtr = 9;
    case 9:
        ctx->unk49 = func_801F6768(inputRepeat, popcount(func_80036EC0()), ctx->unk49);
        func_801E5D60(1, ctx->unk49);
        if (inputNew & PADRdown) {
            *statePtr = 20;
        } else if (inputNew & PADRup) {
            *statePtr = 7;
        }
        break;
    case 10:
        *statePtr = 11;
    case 11:
        *statePtr = 12;
    case 12:
        *statePtr = 13;
    case 13:
        func_801E5CF8(1, ctx->unk49);
        if (ctx->unk52 >= 2) {
            if (inputRepeat & PADLleft) {
                state = 14;
                goto restart;
            } else if (inputRepeat & PADLright) {
                state = 16;
                goto restart;
            }
        }
        listPage = ctx->unk49 / 11;
        ctx->unk49 = listPage * 11 + func_801F6768(inputRepeat, 11, ctx->unk49 % 11);
        ctx->unk28 = func_801E5C08(ctx, ctx->unk45, ctx->charIdx, ctx->unk49);
        if (inputNew & PADRdown) {
            field = &ctx->unk30[ctx->unk49].id;
            id = *field;
            field = &ctx->unk30[ctx->unk49].count;
            count = *field;
            result = func_801E5B88(ctx->unk45, ctx->unk24, ctx->unk46, id, count, ctx->unk47);
            switch (ctx->unk45) {
            case 0:
                status = result > 0 ? func_801E6458(ctx, result, func_80036EC0()) : 2;
                break;
            case 1:
            case 3:
            case 4:
                status = func_801E63F4(result, ctx->unk24, &g_gameState.mainData.itemSlots[0].id);
                break;
            }
            switch (status) {
            case 0:
                ctx->unk4D = ABS(result) - 1;
                *statePtr = 20;
                goto end;
            case 1:
                text = func_801E5854(10);
                break;
            case 3:
                text = func_801E5854(4);
                break;
            case 2:
                sendSpuCommand(5);
                goto end;
            }
            func_801F23D0(0, 104, text);
            setDialogMessage(0, text);
            *statePtr = 21;
        } else if (inputNew & PADRup) {
            *statePtr = 7;
        }
        break;
    case 14:
        sendSpuCommand(1);
        ctx->unk43 = ctx->unk42;
        ctx->unk2C = func_801E595C(ctx->unk28);
        page = ctx->unk49 / 11;
        previousRow = ctx->unk49 % 11;
        if (--page < 0) {
            page = ctx->unk52 - 1;
        }
        ctx->unk49 = page * 11 + previousRow;
        ctx->unk42 = page;
        ctx->unk28 = func_801E5C08(ctx, ctx->unk45, ctx->charIdx, ctx->unk49);
        ctx->unk3A = -(ONE - ONE / 10);
        func_801E5CF8(1, ctx->unk49);
        *statePtr = 15;
        break;
    case 15:
        func_801E5CF8(1, ctx->unk49);
        ctx->unk3A += ONE / 10;
        if (ctx->unk3A >= 0) {
            ctx->unk3A = 0;
            *statePtr = 13;
        }
        if (inputNew & PADLleft) {
            *statePtr = 14;
        }
        if (inputNew & PADLright) {
            *statePtr = 16;
        }
        break;
    case 16:
        sendSpuCommand(1);
        ctx->unk43 = ctx->unk42;
        ctx->unk2C = func_801E595C(ctx->unk28);
        page = ctx->unk49 / 11;
        nextRow = ctx->unk49 % 11;
        if (++page >= ctx->unk52) {
            page = 0;
        }
        ctx->unk49 = page * 11 + nextRow;
        ctx->unk42 = page;
        ctx->unk28 = func_801E5C08(ctx, ctx->unk45, ctx->charIdx, ctx->unk49);
        ctx->unk3A = ONE - ONE / 10;
        func_801E5CF8(1, ctx->unk49);
        *statePtr = 17;
        break;
    case 17:
        func_801E5CF8(1, ctx->unk49);
        ctx->unk3A -= ONE / 10;
        if (ctx->unk3A <= 0) {
            ctx->unk3A = 0;
            *statePtr = 13;
        }
        if (inputNew & PADLleft) {
            *statePtr = 14;
        }
        if (inputNew & PADLright) {
            *statePtr = 16;
        }
        break;
    case 20:
        sendSpuCommand(2);
        ctx->unk3E = ONE;
        switch (ctx->unk45) {
        case 0:
            selectState = 26;
            break;
        case 2:
            selectState = 29;
            ctx->charIdx = findNthSetBit(func_80036EC0(), ctx->unk49);
            break;
        case 1:
        case 3:
        case 4:
            selectState = 40;
            break;
        }
        *statePtr = selectState;
        break;
    case 21:
        sendSpuCommand(5);
        ctx->unk40 = 600;
        setDialogTextSpeed(0, 0);
        openDialogInstant(0);
        *statePtr = 22;
    case 22:
        ctx->unk40--;
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            ctx->unk40 = 0;
        }
        if (ctx->unk40 <= 0) {
            closeDialogInstant(0);
            state = 23;
            goto restart;
        }
        break;
    case 23:
        ctx->state = 0xFF;
        if (ctx->unk45 == 0) {
            state = 25;
            goto restart;
        }
        *statePtr = 24;
    case 24:
        func_801E5E20(ctx);
        ctx->unk3E += ONE / 16;
        if (ctx->unk3E >= ONE) {
            ctx->unk3E = ONE;
            *statePtr = 25;
        }
        break;
    case 25:
        func_801E5E20(ctx);
        ctx->magicId = MAGIC_NONE;
        func_801E5800();
        switch (ctx->unk45) {
        case 2:
            ctx->unk28 = NULL;
            resumeState = 9;
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            resumeState = 13;
            break;
        }
        *statePtr = resumeState;
        break;
    case 26:
        ctx->state = 0;
        *statePtr = 27;
    case 27:
        *statePtr = 28;
    case 28:
        ctx->unk4A = func_801F6768(inputRepeat, popcount(func_80036EC0()), ctx->unk4A);
        ctx->charIdx = findNthSetBit(func_80036EC0(), ctx->unk4A);
        func_801E5E20(ctx);
        func_801E5D98(1, ctx->unk4A);
        if (inputNew & PADRdown) {
            if (func_801E61B4(ctx) == 0) {
                u8 *message = func_801E5854(10);
                func_801F23D0(0, 104, message);
                setDialogMessage(0, message);
                *statePtr = 38;
            } else if ((ctx->unk45 == 0 || ctx->unk45 == 2) && D_801E8C10[ctx->charIdx] == 0xFF) {
                u8 *message = func_801E5854(11);
                func_801F23D0(0, 104, message);
                setDialogMessage(0, message);
                *statePtr = 38;
            } else {
                sendSpuCommand(2);
                state = 40;
                goto restart;
            }
        } else if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 23;
        }
        break;
    case 29:
        ctx->unk42 = ctx->unk4A = ctx->state = 0;
        *statePtr = 30;
    case 30:
        func_801E5E20(ctx);
        ctx->unk3E -= ONE / 16;
        if (ctx->unk3E <= 0) {
            ctx->unk3E = 0;
            *statePtr = 31;
        }
        break;
    case 31:
        *statePtr = 32;
    case 32:
        if (inputRepeat & PADLleft) {
            state = 33;
            goto restart;
        } else if (inputRepeat & PADLright) {
            state = 35;
            goto restart;
        }
        magicPage = ctx->unk4A / 4;
        ctx->unk4A = magicPage * 4 + func_801F6768(inputRepeat, 4, ctx->unk4A % 4);
        ctx->unk28 = func_801E5C08(ctx, ctx->unk45, ctx->charIdx, ctx->unk4A);
        func_801E5E20(ctx);
        func_801E5DD0(1, ctx->unk4A);
        if (inputNew & PADRdown) {
            slotMagicId = g_gameState.chars[ctx->charIdx].magic[ctx->unk4A].magicId;
            entry = func_801E5B88(ctx->unk45, ctx->unk24, ctx->unk46, slotMagicId, g_gameState.chars[ctx->charIdx].magic[ctx->unk4A].quantity, ctx->unk47);
            func_801E6338(slotMagicId, func_80036EC0());
            if (entry > 0) {
                func_801E6338(ctx->unk24[entry - 1].unk07, func_80036EC0());
                if (D_801E8C10[ctx->charIdx] != 0xFF) {
                    ctx->magicId = ctx->unk24[entry - 1].unk07;
                    if (func_801E5F48(ctx->charIdx, ctx->magicId) == 100) {
                        u8 *message = func_801E5854(10);
                        func_801F23D0(0, 104, message);
                        setDialogMessage(0, message);
                        *statePtr = 38;
                        break;
                    }
                    ctx->unk4D = entry - 1;
                    sendSpuCommand(2);
                    state = 40;
                    goto restart;
                }
                slotText = func_801E5854(11);
                func_801F23D0(0, 104, slotText);
                setDialogMessage(0, slotText);
                *statePtr = 38;
                break;
            }
            sendSpuCommand(5);
        }
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            *statePtr = 23;
        }
        break;
    case 33:
        sendSpuCommand(1);
        ctx->unk43 = ctx->unk42;
        ctx->unk2C = func_801E595C(ctx->unk28);
        page = ctx->unk4A / 4;
        magicRow = ctx->unk4A % 4;
        if (--page < 0) {
            page = MAGIC_SLOT_COUNT / 4 - 1;
        }
        ctx->unk4A = page * 4 + magicRow;
        ctx->unk42 = page;
        ctx->unk28 = func_801E5C08(ctx, ctx->unk45, ctx->charIdx, ctx->unk4A);
        ctx->unk3A = -(ONE - ONE / 10);
        func_801E5D60(0, ctx->unk49);
        func_801E5DD0(1, ctx->unk4A);
        *statePtr = 34;
        break;
    case 34:
        func_801E5D60(0, ctx->unk49);
        func_801E5DD0(1, ctx->unk4A);
        ctx->unk3A += ONE / 10;
        if (ctx->unk3A >= 0) {
            ctx->unk3A = 0;
            *statePtr = 32;
        }
        if (inputNew & PADLleft) {
            *statePtr = 33;
        }
        if (inputNew & PADLright) {
            *statePtr = 35;
        }
        break;
    case 35:
        sendSpuCommand(1);
        ctx->unk43 = ctx->unk42;
        ctx->unk2C = func_801E595C(ctx->unk28);
        page = ctx->unk4A / 4;
        magicRow = ctx->unk4A % 4;
        if (++page >= MAGIC_SLOT_COUNT / 4) {
            page = 0;
        }
        ctx->unk4A = page * 4 + magicRow;
        ctx->unk42 = page;
        ctx->unk28 = func_801E5C08(ctx, ctx->unk45, ctx->charIdx, ctx->unk4A);
        ctx->unk3A = ONE - ONE / 10;
        func_801E5D60(0, ctx->unk49);
        func_801E5DD0(1, ctx->unk4A);
        *statePtr = 36;
        break;
    case 36:
        func_801E5D60(0, ctx->unk49);
        func_801E5DD0(1, ctx->unk4A);
        ctx->unk3A -= ONE / 10;
        if (ctx->unk3A <= 0) {
            ctx->unk3A = 0;
            *statePtr = 32;
        }
        if (inputNew & PADLleft) {
            *statePtr = 33;
        }
        if (inputNew & PADLright) {
            *statePtr = 35;
        }
        break;
    case 38:
        sendSpuCommand(5);
        ctx->unk40 = 600;
        setDialogTextSpeed(0, 0);
        openDialogInstant(0);
        *statePtr = 39;
    case 39:
        ctx->unk40--;
        if (inputNew & (PADRup | PADRdown)) {
            func_801F7BEC(inputNew);
            ctx->unk40 = 0;
        }
        if (ctx->unk40 <= 0) {
            closeDialogInstant(0);
            state = 37;
            goto restart;
        }
        break;
    case 37:
        func_801E5E20(ctx);
        switch (ctx->unk45) {
        case 0:
            returnState = 28;
            break;
        case 2:
            returnState = 32;
            ctx->charIdx = findNthSetBit(func_80036EC0(), ctx->unk49);
            break;
        case 1:
        case 3:
        case 4:
            returnState = 23;
            break;
        }
        *statePtr = returnState;
        break;
    case 40:
        func_801E5E20(ctx);
        func_801E5EF0(ctx);
        ctx->unk4C = func_801E61B4(ctx);
        ctx->unk51 = ctx->refineCount = 1;
        *statePtr = 41;
        break;
    case 41:
        func_801E5E20(ctx);
        func_801E5EF0(ctx);
        if (inputNew & PADRup) {
            sendSpuCommand(3);
            ctx->unk51 = 0;
            state = 37;
            goto restart;
        }
        changed = 0;
        if (inputRepeat & PADLdown) {
            if (ctx->refineCount < ctx->unk4C) {
                sendSpuCommand(1);
                ctx->refineCount += 10;
                changed = 1;
            }
            if (ctx->refineCount > ctx->unk4C) {
                ctx->refineCount = ctx->unk4C;
            }
        }
        if ((inputRepeat & PADLright) && !changed && ctx->refineCount < ctx->unk4C) {
            sendSpuCommand(1);
            ctx->refineCount++;
            changed = 1;
        }
        if ((inputRepeat & PADLleft) && !changed && ctx->refineCount >= 2) {
            sendSpuCommand(1);
            ctx->refineCount--;
            changed = 1;
        }
        if ((inputRepeat & PADLup) && !changed) {
            if (ctx->refineCount >= 2) {
                sendSpuCommand(1);
                ctx->refineCount -= 10;
            }
            if (ctx->refineCount <= 0) {
                ctx->refineCount = 1;
            }
        }
        if (inputNew & PADRdown) {
            ctx->unk51 = 0;
            state = 42;
            goto restart;
        }
        break;
    case 42:
        playSoundEffect(29);
        state = func_801E64B4(ctx) || ctx->unk45 == 2 ? 37 : 23;
        goto restart;
    case 43:
        *statePtr = 44;
    case 44:
        ctx->unk38 -= ONE / 16;
        if (ctx->unk38 <= 0) {
            ctx->unk38 = 0;
            func_801F18FC(ctx->unk00);
            func_801F0BB0();
            *statePtr = 4;
        }
        func_801E5E88(ctx);
        break;
    }
end:
    func_801F0948(ctx->unk38);
}

/**
 * @brief Return direction indicator based on sign of input.
 *
 * @param a0 Input value
 * @return 0 if a0 == 0, 7 if a0 > 0, 1 if a0 < 0
 */
s32 func_801E76A8(s32 a0) {
    s32 v0;
    if (a0 != 0) goto L1;
    v0 = 0;
L1:
    if (a0 <= 0) goto L2;
    v0 = 7;
L2:
    if (a0 >= 0) goto L3;
    v0 = 1;
L3:
    return v0;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E76D4);

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E7858);

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E79C8);

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E7B00);

static void *func_801E7C9C(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *text;
    s32 width;
    s32 x;
    s32 y;
    MenuDisplayConfig *config;

    y = arg3 + 6;
    text = getAbilityName(arg4);
    width = getFirstLineWidth(text);
    width = 244 - width;
    x = width / 2;
    x += arg2;
    arg1 = func_801F0FEC(arg0, arg1, x, y, text, DIALOG_COLOR_WHITE);
    config = &g_menuDisplayCfg;
    config->iconType = ICON_INFO;
    config->iconSubType = 0;
    config->windowBackgroundRect.x = arg2;
    config->windowBackgroundRect.y = arg3;
    config->windowBackgroundRect.w = 244;
    config->windowBackgroundRect.h = 22;
    return DrawMenuWindow(arg0, arg1, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * @brief Render text entry from data table at computed position.
 *
 * Looks up a pointer from the g_menuDisplayCfg table at index a2, decodes it
 * with decodeMessage, then renders at position computed from g_menuDisplayCfg
 * base coordinates plus offsets.
 *
 * @param a0 Render context
 * @param a1 Return value if no entry found
 * @param a2 Table index for entry lookup
 * @param a3 Unused
 * @param arg5 X offset added to base position
 * @return Result of func_801F0FEC if entry exists, otherwise a1
 */
INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E7D88);

/**
 * @brief Configure display parameters and invoke callback for extension rendering.
 *
 * Sets up g_menuDisplayCfg display configuration with the given position and size,
 * stores the pointer at a0+0x28 as the data source, reads scroll offset from
 * a0+0x3A, then calls func_801EFBB4 with func_801E7D88 as the render callback.
 *
 * @param a0 Pointer to source data structure
 * @param a1 First callback parameter (passed as a0 to func_801EFBB4)
 * @param a2 Second callback parameter (passed as a1 to func_801EFBB4)
 * @param a3 X position for the display configuration
 * @param arg5 Y position for the display configuration
 */
void func_801E7E38(u8 *a0, void *a1, void *a2, s32 a3, s32 arg5) {
    s32 cfg = (s32)&g_menuDisplayCfg;
    *(u8 *)(cfg + 0x10) = 0x55;
    *(u8 *)(cfg + 0x11) = 0;
    *(s16 *)&g_menuDisplayCfg = a3;
    *(s16 *)(cfg + 0x04) = 0x144;
    *(s16 *)(cfg + 0x06) = 0x1A;
    *(u8 *)(cfg + 0x13) = 1;
    *(u8 *)(cfg + 0x16) = 0;
    *(u8 *)(cfg + 0x17) = 1;
    *(s16 *)(cfg + 0x02) = arg5;
    *(s16 *)(cfg + 0x14) = *(u16 *)(a0 + 0x3A);
    *(s32 *)(cfg + 0x20) = (s32)(a0 + 0x28);
    {
        func_801EFBB4(a1, a2, func_801E7D88);
    }
}

/**
 * @brief Render a character/magic equipment row + selection highlight.
 *
 * If @p ctx->state is < 0xFF, draws the character name, the equipped
 * magic name, and a colored count indicator pulled from D_801E8C10
 * (treated as 0 when 0xFF). Always finishes by configuring the panel
 * box (size 0xA8 × 0x28 at @p x,@p y) and dispatching the draw via
 * DrawMenuWindow with g_menuTint[MENU_TINT_NORMAL].
 *
 * @param ctx        Extension menu context (charIdx/magicId at +0x48/0x4B).
 * @param renderCtx  Render context handle.
 * @param cursorY    Current OT cursor position.
 * @param x          Panel X position.
 * @param y          Panel Y position (5th arg, on stack).
 * @return           Final OT cursor position from DrawMenuWindow.
 */
void *func_801E7EB4(ExtMenuCtx *ctx, void *renderCtx, void *cursorY, s32 x, s32 y) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;

    if (ctx->state < 0xFF) {
        CharacterData *charEntry;
        s32 byteVal;
        s32 textY;
        s32 textX;
        s32 textAttr;

        textAttr = func_801F3FB4(func_801F57A4(ctx->charIdx) & 0xFFFF);
        textX = x + 8;
        textY = y + 8;
        charEntry = &g_gameState.chars[ctx->charIdx];
        cursorY = func_801F0FEC(renderCtx, cursorY, textX, textY,
                                getCharName(charEntry->characterId), textAttr);

        textAttr = 7;
        textX = x + 0x22;
        textY = y + 0x18;
        cursorY = func_801F0FEC(renderCtx, cursorY, textX, textY,
                                getMagicNamePtr(ctx->magicId), textAttr);

        byteVal = D_801E8C10[ctx->charIdx];
        textX = x + 0x88;
        if (byteVal == 0xFF) {
            byteVal = 0;
        }
        cursorY = drawNumberMenuTint(renderCtx, cursorY,
                                         ((textY << 15) << 1) | (textX & 0xFFFF),
                                         byteVal, textAttr);
    }

    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = x;
    cfg->windowBackgroundRect.y = y;
    cfg->windowBackgroundRect.w = 168;
    cfg->windowBackgroundRect.h = 40;
    return DrawMenuWindow(renderCtx, cursorY, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E8058);

static void *func_801E81C8(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, u16 arg5) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 textX = arg2 + 8;
    s32 textY = arg3 + 10;
    s32 i;

    for (i = 0; i < CHARACTER_COUNT; i++) {
        if ((arg5 >> i) & 1) {
            arg1 = func_801E8058(arg0, arg1, textX, textY, i);
            textY += 13;
        }
    }
    cfg->iconType = ICON_NAME;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg2;
    cfg->windowBackgroundRect.y = arg3;
    cfg->windowBackgroundRect.w = 168;
    cfg->windowBackgroundRect.h = 120;
    return DrawMenuWindow(arg0, arg1, arg4, g_menuTint[MENU_TINT_NORMAL]);
}

static void *func_801E82B4(ExtMenuCtx *arg0, u32 *ot, void *arg2, s32 arg3, s32 arg4) {
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    u8 text[256];
    s32 color = DIALOG_COLOR_WHITE;
    s32 input;
    s32 size;
    s32 width;
    s32 textX;
    s32 textY;
    s32 numX;
    s32 output;

    ot = &ot[REFINE_WINDOW_OT_INDEX];
    func_801E5A94(arg0->unk45, &arg0->unk24[arg0->unk4D], text);
    size = getTextSize(text) & 0xFFFF;
    if (size >= 190) {
        width = size + 16;
        arg3 = (384 - width) / 2;
        textX = arg3 + 8;
    } else {
        width = 206;
        textX = arg3 + (width - size) / 2;
    }
    arg2 = func_801F0FEC(ot, arg2, textX, arg4 + 8, text, color);
    numX = width - 8;
    output = arg0->unk50 + arg0->refineCount * arg0->unk24[arg0->unk4D].unk02;
    input = arg0->unk4E - arg0->refineCount * arg0->unk24[arg0->unk4D].unk06;
    output = CLAMP(output, 0, 100);

    textX = arg3 + 11;
    textY = arg4 + 50;
    arg2 = func_801F0FEC(ot, arg2, textX, textY, func_801E59A0(arg0->unk45, &arg0->unk24[arg0->unk4D]), color);
    textX = arg3 + numX;
    arg2 = drawNumberMenuTint(ot, arg2, (textY << 16) | (textX & 0xFFFF), input, color);
    textX = arg3 + 11;
    textY = arg4 + 64;
    arg2 = func_801F0FEC(ot, arg2, textX, textY, func_801E5854(9), color);
    textX = arg3 + numX;
    arg2 = drawNumberMenuTint(ot, arg2, (textY << 16) | (textX & 0xFFFF), arg0->refineCount, color);
    textX = arg3 + 11;
    textY = arg4 + 78;
    arg2 = func_801F0FEC(ot, arg2, textX, textY, func_801E5A1C(arg0->unk45, &arg0->unk24[arg0->unk4D]), color);
    textX = arg3 + numX;
    arg2 = drawNumberMenuTint(ot, arg2, (textY << 16) | (textX & 0xFFFF), output, color);

    cfg->iconType = ICON_NONE;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = arg3;
    cfg->windowBackgroundRect.y = arg4;
    cfg->windowBackgroundRect.w = width;
    cfg->windowBackgroundRect.h = 96;
    arg2 = DrawMenuWindow(ot, arg2, ONE, g_menuTint[MENU_TINT_NORMAL]);
    return arg2;
}

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E8598);

INCLUDE_ASM("asm/ovl/menuext/nonmatchings/menuext", func_801E8840);
