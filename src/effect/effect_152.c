/**
 * @file effect_152.c
 * @brief Ultrasonic Waves
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object8.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"

#define FUNC_801A1C70_UNK_LIMIT_9 9
#define FUNC_801A1C70_UNK_COUNT_2 2
#define FUNC_801A1C70_UNK_LIMIT_4 4
#define FUNC_801A1F98_UNK_LIMIT_14 14
#define FUNC_801A1F98_UNK_COUNT_1 1
#define FUNC_801A1F98_UNK_LIMIT_4 4
#define FUNC_801A22B0_UNK_LIMIT_14 14
#define FUNC_801A22B0_UNK_COUNT_1 1
#define FUNC_801A22B0_UNK_LIMIT_4 4


#define D_801D4F80_COUNT 100
#define D_801D4F80_FLAG_01 0x1
#define D_801D4F80_FLAG_02 0x2
#define D_801D4F80_FLAG_04 0x4

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ u8 pad10[8];
} D_801D4F80_Struct;

typedef struct {
    /** 0x00 */ u8 unk00[12];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 pad0E[2];
    /** 0x10 */ SVECTOR unk10;
} func_801A1C70_arg0;

extern BattleSpriteAnim D_801D3730;
extern BattleSpriteAnim D_801D3B24;
extern BattleSpriteAnim D_801D3C14;
extern void *D_801D4F44;
extern D_801D4F80_Struct D_801D4F80[D_801D4F80_COUNT];

static s32 func_801A1C70(func_801A1C70_arg0 *arg0);
static s32 func_801A1F98(func_801A1C70_arg0 *arg0);
static s32 func_801A22B0(func_801A1C70_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0104);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0498);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0888);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A0D98);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A13A8);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A152C);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A1660);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A198C);

static s32 func_801A1C70(func_801A1C70_arg0 *arg0) {
    BattleSpritePrim *prim;
    D_801D4F80_Struct *particle;
    s32 active;
    s32 i;
    s32 j;
    s16 nextOffset;
    u16 frame;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D3730;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    for (i = 0; i < D_801D4F80_COUNT; i++) {
        if (D_801D4F80[i].unk00 & D_801D4F80_FLAG_01) {
            prim->frame = D_801D4F80[i].unk04;
            func_800C96E4(&D_801D4F80[i].unk08, D_801D4F80[i].unk06, -(D_801D4F80[i].unk06 >> 4));
            D_801D4F44 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D4F44);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4F80[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801D4F80[i].unk00 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    frame = arg0->unk0C;
    if (frame < FUNC_801A1C70_UNK_LIMIT_9) {
        for (i = 0; i < FUNC_801A1C70_UNK_COUNT_2; i++) {
            for (j = 0; j < D_801D4F80_COUNT; j++) {
                if (D_801D4F80[j].unk00 == 0) {
                    break;
                }
            }
            if (j >= D_801D4F80_COUNT) {
                break;
            }
            particle = &D_801D4F80[j];
            particle->unk00 = D_801D4F80_FLAG_01;
            particle->unk04 = 0;
            particle->unk06 = rand() % 1792 + 768;
            particle->unk08 = arg0->unk10;
            particle->unk08.vx += rand() % 800 - 400;
            particle->unk08.vy += rand() % 800 - 400;
            particle->unk08.vz += rand() % 800 - 400;
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < FUNC_801A1C70_UNK_LIMIT_4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A1F98(func_801A1C70_arg0 *arg0) {
    BattleSpritePrim *prim;
    D_801D4F80_Struct *particle;
    s32 active;
    s32 i;
    s32 j;
    s16 nextOffset;
    u16 frame;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D3B24;
    prim->flags = 0;
    active = 0;
    for (i = 0; i < D_801D4F80_COUNT; i++) {
        if (D_801D4F80[i].unk00 & D_801D4F80_FLAG_02) {
            prim->frame = D_801D4F80[i].unk04;
            func_800C96E4(&D_801D4F80[i].unk08, D_801D4F80[i].unk06, -(D_801D4F80[i].unk06 >> 4));
            D_801D4F44 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D4F44);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4F80[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801D4F80[i].unk00 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    frame = arg0->unk0C;
    if (frame < FUNC_801A1F98_UNK_LIMIT_14) {
        for (i = 0; i < FUNC_801A1F98_UNK_COUNT_1; i++) {
            for (j = 0; j < D_801D4F80_COUNT; j++) {
                if (D_801D4F80[j].unk00 == 0) {
                    break;
                }
            }
            if (j >= D_801D4F80_COUNT) {
                break;
            }
            particle = &D_801D4F80[j];
            particle->unk00 = D_801D4F80_FLAG_02;
            particle->unk04 = 0;
            particle->unk06 = rand() % 1024 + 768;
            particle->unk08 = arg0->unk10;
            particle->unk08.vx += rand() % 900 - 450;
            particle->unk08.vy += rand() % 900 - 450;
            particle->unk08.vz += rand() % 900 - 450;
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < FUNC_801A1F98_UNK_LIMIT_4 || active != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A22B0(func_801A1C70_arg0 *arg0) {
    BattleSpritePrim *prim;
    D_801D4F80_Struct *particle;
    s32 active;
    s32 i;
    s32 j;
    s16 nextOffset;
    u16 frame;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D3C14;
    prim->flags = 0;
    active = 0;
    for (i = 0; i < D_801D4F80_COUNT; i++) {
        if (D_801D4F80[i].unk00 & D_801D4F80_FLAG_04) {
            prim->frame = D_801D4F80[i].unk04;
            func_800C96E4(&D_801D4F80[i].unk08, D_801D4F80[i].unk06, -(D_801D4F80[i].unk06 >> 4));
            D_801D4F44 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801D4F44);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801D4F80[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801D4F80[i].unk00 = 0;
                } else {
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    frame = arg0->unk0C;
    if (frame < FUNC_801A22B0_UNK_LIMIT_14) {
        for (i = 0; i < FUNC_801A22B0_UNK_COUNT_1; i++) {
            for (j = 0; j < D_801D4F80_COUNT; j++) {
                if (D_801D4F80[j].unk00 == 0) {
                    break;
                }
            }
            if (j >= D_801D4F80_COUNT) {
                break;
            }
            particle = &D_801D4F80[j];
            particle->unk00 = D_801D4F80_FLAG_04;
            particle->unk04 = 0;
            particle->unk06 = rand() % 1280 + 1280;
            particle->unk08 = arg0->unk10;
            particle->unk08.vx += rand() % 900 - 450;
            particle->unk08.vy += rand() % 900 - 450;
            particle->unk08.vz += rand() % 900 - 450;
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < FUNC_801A22B0_UNK_LIMIT_4 || active != 0) {
        return 0;
    }
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A25D8);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A2B6C);

INCLUDE_ASM("asm/ovl/effect_152/nonmatchings/effect_152", func_801A2BC4);
