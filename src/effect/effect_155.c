/**
 * @file effect_155.c
 * @brief Sand Storm
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libc.h"

#define FUNC_801A0A28_UNK_LIMIT_53 53
#define FUNC_801A0A28_UNK_COUNT_3 3
#define FUNC_801A0A28_UNK_LIMIT_4 4
#define FUNC_801A0DE8_UNK_LIMIT_41 41
#define FUNC_801A0DE8_UNK_COUNT_5 5
#define FUNC_801A0DE8_UNK_LIMIT_4 4


#define EFFECT_155_ENTRY_COUNT 100
#define EFFECT_155_ENTRY_FLAG_UNK01 0x1

typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ s16 unk02;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
} func_801A0DE8_unk08;

typedef struct {
    /** 0x00 */ u8 unk00[12];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 pad0E[22];
} func_801A0A28_arg0;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ func_801A0DE8_unk08 unk08;
    /** 0x10 */ SVECTOR unk10;
} D_801D120C_entry;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ func_801A0DE8_unk08 unk08;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
} D_801D1B6C_entry;

extern BattleSpriteAnim D_801BBF24;
extern BattleSpriteAnim D_801BC0D0;
extern u8 *D_801CF8DC;
extern func_801A0DE8_unk08 D_801CF8F4;
extern D_801D120C_entry D_801D120C[EFFECT_155_ENTRY_COUNT];
extern D_801D1B6C_entry D_801D1B6C[EFFECT_155_ENTRY_COUNT];

static s32 func_801A0A28(func_801A0A28_arg0 *arg0);
static s32 func_801A0DE8(func_801A0A28_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A0114);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A0280);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A03C0);

static s32 func_801A0A28(func_801A0A28_arg0 *arg0) {
    VECTOR dir;
    BattleSpritePrim *prim;
    D_801D120C_entry *entry;
    s32 count;
    s32 value;
    s32 i;
    s32 j;
    s16 next;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801BBF24;
    prim->flags = 0;
    count = 0;
    for (i = 0; i < EFFECT_155_ENTRY_COUNT; i++) {
        if (D_801D120C[i].unk00 & EFFECT_155_ENTRY_FLAG_UNK01) {
            prim->frame = D_801D120C[i].unk04;
            func_800C96E4(&D_801D120C[i].unk08, D_801D120C[i].unk06, -(D_801D120C[i].unk06 >> 4));
            D_801CF8DC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF8DC);
            if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
                continue;
            }
            D_801D120C[i].unk04++;
            next = prim->nextOffset;
            if (next < 0) {
                D_801D120C[i].unk00 = 0;
                continue;
            }
            count++;
            D_801D120C[i].unk08.unk00 += D_801D120C[i].unk10.vx;
            D_801D120C[i].unk08.unk04 += D_801D120C[i].unk10.vz;
            D_801D120C[i].unk10.vx -= D_801D120C[i].unk10.vx >> 3;
            D_801D120C[i].unk10.vz -= D_801D120C[i].unk10.vz >> 3;
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0C >= 0 && arg0->unk0C < FUNC_801A0A28_UNK_LIMIT_53) {
        for (i = 0; i < FUNC_801A0A28_UNK_COUNT_3; i++) {
            for (j = 0; j < EFFECT_155_ENTRY_COUNT; j++) {
                if (D_801D120C[j].unk00 == 0) {
                    break;
                }
            }
            if (j >= EFFECT_155_ENTRY_COUNT) {
                break;
            }
            entry = &D_801D120C[j];
            entry->unk00 = EFFECT_155_ENTRY_FLAG_UNK01;
            entry->unk04 = 0;
            entry->unk06 = rand() % 2560 + 1792;
            value = rand() % ONE;
            dir.vx = rcos(value);
            dir.vz = rsin(value);
            value = rand() % 200 + 150;
            entry->unk08 = D_801CF8F4;
            entry->unk08.unk00 += value * dir.vx >> 12;
            entry->unk08.unk04 += value * dir.vz >> 12;
            value = rand() % 150 + 60;
            entry->unk10.vx = value * dir.vx >> 12;
            entry->unk10.vz = value * dir.vz >> 12;
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < FUNC_801A0A28_UNK_LIMIT_4 || count != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A0DE8(func_801A0A28_arg0 *arg0) {
    func_801A0DE8_unk08 pos;
    BattleSpritePrim *prim;
    D_801D1B6C_entry *entry;
    s32 count;
    s32 i;
    s32 j;
    s16 next;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801BC0D0;
    prim->flags = 0;
    count = 0;
    for (i = 0; i < EFFECT_155_ENTRY_COUNT; i++) {
        if (D_801D1B6C[i].unk00 & EFFECT_155_ENTRY_FLAG_UNK01) {
            prim->frame = D_801D1B6C[i].unk04 >> 1;
            pos = D_801D1B6C[i].unk08;
            pos.unk00 += D_801D1B6C[i].unk10 * rcos(D_801D1B6C[i].unk14) >> 12;
            pos.unk04 += D_801D1B6C[i].unk10 * rsin(D_801D1B6C[i].unk14) >> 12;
            func_800C96E4(&pos, D_801D1B6C[i].unk06, -(D_801D1B6C[i].unk06 >> 4));
            D_801CF8DC = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF8DC);
            if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
                continue;
            }
            D_801D1B6C[i].unk04++;
            next = prim->nextOffset;
            if (next < 0) {
                D_801D1B6C[i].unk00 = 0;
                continue;
            }
            count++;
            D_801D1B6C[i].unk08.unk02 += D_801D1B6C[i].unk08.unk06;
            D_801D1B6C[i].unk08.unk06 += D_801D1B6C[i].unk08.unk06 >> 4;
            D_801D1B6C[i].unk10 += D_801D1B6C[i].unk12;
            D_801D1B6C[i].unk12 -= D_801D1B6C[i].unk12 >> 3;
            D_801D1B6C[i].unk14 += D_801D1B6C[i].unk16;
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0C >= 0 && arg0->unk0C < FUNC_801A0DE8_UNK_LIMIT_41) {
        for (i = 0; i < FUNC_801A0DE8_UNK_COUNT_5; i++) {
            for (j = 0; j < EFFECT_155_ENTRY_COUNT; j++) {
                if (D_801D1B6C[j].unk00 == 0) {
                    break;
                }
            }
            if (j >= EFFECT_155_ENTRY_COUNT) {
                break;
            }
            entry = &D_801D1B6C[j];
            entry->unk00 = EFFECT_155_ENTRY_FLAG_UNK01;
            entry->unk04 = 0;
            entry->unk06 = rand() % 1536 + 1024;
            entry->unk08 = D_801CF8F4;
            entry->unk08.unk02 = -(rand() % 400 + 50);
            entry->unk08.unk06 = -(rand() % 120 + 50);
            entry->unk10 = entry->unk12 = rand() % 240 + 120;
            entry->unk14 = rand() % ONE;
            entry->unk16 = -(rand() % 110 + 20);
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < FUNC_801A0DE8_UNK_LIMIT_4 || count != 0) {
        return 0;
    }
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A1240);

INCLUDE_ASM("asm/ovl/effect_155/nonmatchings/effect_155", func_801A17C8);
