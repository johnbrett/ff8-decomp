/**
 * @file effect_186.c
 * @brief Blaster
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libc.h"

#define EFFECT_186_ENTRY_COUNT 100
#define EFFECT_186_ODD 0x1
#define EFFECT_186_ENTRY_UNK01 0x1

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} Effect186Task;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
} Effect186Entry;

typedef struct {
    /** 0x00 */ s16 vx;
    /** 0x02 */ s16 vy;
    /** 0x04 */ s16 vz;
    /** 0x06 */ s16 unk06;
} Effect186Vector;

typedef union {
    /** 0x00 */ SVECTOR svector;
    /** 0x00 */ Effect186Vector vector;
} Effect186VectorView;

extern BattleSpriteAnim D_801DAD80;
extern BattleSpriteAnim D_801DAF2C;
extern s32 D_801DD94C[7];
extern s32 D_801DD978;
extern s32 D_801DE7C0;
extern u8 *D_801DE7D4;
extern SVECTOR D_801DE7D8;
extern SVECTOR D_801DE7E0;
extern Effect186VectorView D_801DE7E8;
extern VECTOR D_801DE810;
extern Effect186Entry D_801E1B40[EFFECT_186_ENTRY_COUNT];

s32 func_801A0240(Effect186Task *arg0);
s32 func_801A0400(Effect186Task *arg0);
s32 func_801A0884(Effect186Task *arg0);
static s32 func_801A0544(Effect186Task *arg0);
static s32 func_801A0AC0(Effect186Task *arg0);
static s32 func_801A0C44(Effect186Task *arg0);
static s32 func_801A1098(Effect186Task *arg0);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0240);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0400);

static s32 func_801A0544(Effect186Task *arg0) {
    SVECTOR pos;
    Effect186Task *task;
    s32 frame;
    s32 start;
    s32 end;

    func_800B3960(&D_800EF2D0[D_801DD978], 49, ONE, &pos);
    func_800B3960(&D_800EF2D0[D_801DD978], 50, ONE, &D_801DE7E8.svector);
    D_801DE810.vx = pos.vx - D_801DE7E8.vector.vx;
    D_801DE810.vy = pos.vy - D_801DE7E8.vector.vy;
    D_801DE810.vz = pos.vz - D_801DE7E8.vector.vz;
    D_801DE7E8.vector.unk06 = SquareRoot0(VectorNormal(&D_801DE810, &D_801DE810));
    D_801DE7E8.vector.vx = (D_801DE7E8.vector.vx + pos.vx) / 2;
    D_801DE7E8.vector.vy = (D_801DE7E8.vector.vy + pos.vy) / 2;
    D_801DE7E8.vector.vz = (D_801DE7E8.vector.vz + pos.vz) / 2;
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    end = D_801DD94C[arg0->unk0E];
    start = D_801DD94C[arg0->unk0E - 1];
    frame = arg0->unk0C;
    if (frame < end && frame >= start && frame == start) {
        if (arg0->unk0E & EFFECT_186_ODD) {
            task = func_800B2A84(&D_801DE7C0, func_801A0240);
            task->unk0C = 0;
            task->unk0E = end - frame;
            task->unk1C = 1664;
            task->unk20 = 1024;
            task = func_800B2A84(&D_801DE7C0, func_801A0400);
            task->unk0C = 0;
            task->unk0E = end - frame;
            task->unk1C = rand() % 768 + 2304;
            task->unk20 = task->unk22 = task->unk0E / 2;
        }
        arg0->unk0E++;
    }
    arg0->unk0C++;
    return (arg0->unk0C >= 40) * 2;
}

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A07D0);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A0884);

static s32 func_801A0AC0(Effect186Task *arg0) {
    Effect186Task *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0C >= 0 && arg0->unk0C <= 12 && (arg0->unk0C & EFFECT_186_ODD)) {
        task = func_800B2A84(&D_801DE7C0, func_801A0884);
        task->unk0C = 0;
        task->unk0E = rand() % 10 + 10;
        task->unk18 = (arg0->unk0E & EFFECT_186_ODD) ? -512 : 512;
        task->unk1A = rand() % 5;
        task->unk1C = rand() % 2560 + 2816;
        task->unk1E = task->unk1C / 4;
        task->unk22 = 4;
        task->unk20 = task->unk0E - 4;
        arg0->unk0E++;
    }
    arg0->unk0C++;
    return (arg0->unk0C >= 30) * 2;
}

static s32 func_801A0C44(Effect186Task *arg0) {
    BattleSpritePrim *prim;
    Effect186Entry *entry;
    Effect186Entry *entry2;
    s16 nextOffset;
    s32 count;
    s32 i;
    s32 j;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    count = 0;
    prim->anim = &D_801DAF2C;
    prim->flags = 0;
    for (i = 0; i < EFFECT_186_ENTRY_COUNT; i++) {
        if (D_801E1B40[i].unk00 & EFFECT_186_ENTRY_UNK01) {
            prim->frame = D_801E1B40[i].unk04;
            func_800C96E4(&D_801E1B40[i].unk08, D_801E1B40[i].unk06, -(D_801E1B40[i].unk06 >> 4));
            D_801DE7D4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DE7D4);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E1B40[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801E1B40[i].unk00 = 0;
                } else {
                    count++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0C >= 0 && arg0->unk0C <= 16) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < EFFECT_186_ENTRY_COUNT; j++) {
                if (D_801E1B40[j].unk00 == 0) {
                    break;
                }
            }
            if (j >= EFFECT_186_ENTRY_COUNT) {
                break;
            }
            entry = &D_801E1B40[j];
            entry->unk00 = EFFECT_186_ENTRY_UNK01;
            entry->unk04 = 0;
            entry->unk06 = rand() % 512 + 1280;
            entry->unk08 = D_801DE7D8;
            entry->unk08.vx += rand() % 320 - 160;
            entry->unk08.vy += rand() % 320 - 160;
            entry->unk08.vz += rand() % 320 - 160;
            for (j = 0; j < EFFECT_186_ENTRY_COUNT; j++) {
                if (D_801E1B40[j].unk00 == 0) {
                    break;
                }
            }
            if (j >= EFFECT_186_ENTRY_COUNT) {
                break;
            }
            entry2 = &D_801E1B40[j];
            entry2->unk00 = EFFECT_186_ENTRY_UNK01;
            entry2->unk04 = 0;
            entry2->unk06 = rand() % 1280 + 1792;
            entry2->unk08 = D_801DE7E0;
            entry2->unk08.vx += rand() % 520 - 260;
            entry2->unk08.vy += rand() % 520 - 260;
            entry2->unk08.vz += rand() % 520 - 260;
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < 4 || count != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1098(Effect186Task *arg0) {
    BattleSpritePrim *prim;
    u8 fade;

    func_800C96E4(&D_801DE7D8, arg0->unk1C, -(arg0->unk1C >> 4));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801DAD80;
    prim->frame = arg0->unk0C & 0xF;
    prim->flags = 0;
    if (arg0->unk0C >= 14) {
        fade = (arg0->unk0C - 14) * 16;
        prim->colour.r = prim->colour.g = prim->colour.b = 128 - fade;
        prim->flags |= BATTLE_SPRITE_FLAG_COLOUR;
    }
    D_801DE7D4 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DE7D4);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    arg0->unk0C++;
    return (arg0->unk0C >= 22) * 2;
}

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A11A8);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A1414);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A1A10);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A207C);

INCLUDE_ASM("asm/ovl/effect_186/nonmatchings/effect_186", func_801A20D4);
