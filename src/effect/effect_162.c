/**
 * @file effect_162.c
 * @brief Fated Circle
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object8.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"

#define FUNC_801B1C80_UNK_LIMIT_2 2
#define FUNC_801B1C80_UNK_COUNT_10 10
#define FUNC_801B1C80_UNK_LIMIT_16 16
#define FUNC_801B4BA0_UNK_LIMIT_7 7
#define FUNC_801B4BA0_UNK_COUNT_5 5
#define FUNC_801B4BA0_UNK_LIMIT_16 16


#define D_801E96F8_COUNT 80
#define D_801E96F8_UNK01 0x1

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ SVECTOR unk10;
} D_801E96F8_Struct;

typedef struct {
    /** 0x00 */ u8 unk00[12];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ SVECTOR unk10;
} func_801B1C80_arg0;

extern BattleSpriteAnim D_801E10C8;
extern BattleSpriteAnim D_801E14F0;
extern u8 *D_801E937C;
extern D_801E96F8_Struct D_801E96F8[D_801E96F8_COUNT];

static s32 func_801B1C80(func_801B1C80_arg0 *arg0);
static s32 func_801B4BA0(func_801B1C80_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0000);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0140);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B05FC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B06D8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0B2C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B0FBC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B10A4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B115C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1228);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1348);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B1A90);

static s32 func_801B1C80(func_801B1C80_arg0 *arg0) {
    VECTOR direction;
    BattleSpritePrim *prim;
    D_801E96F8_Struct *particle;
    s32 i;
    s32 j;
    s32 active;
    s32 speed;
    s16 nextOffset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E10C8;
    prim->flags = 0;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk00 & D_801E96F8_UNK01) {
            prim->frame = D_801E96F8[i].unk04;
            func_800C96E4(&D_801E96F8[i].unk08, D_801E96F8[i].unk06, -(D_801E96F8[i].unk06 >> 4));
            D_801E937C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801E96F8[i].unk00 = 0;
                } else {
                    D_801E96F8[i].unk08.vx += D_801E96F8[i].unk10.vx;
                    D_801E96F8[i].unk08.vz += D_801E96F8[i].unk10.vz;
                    D_801E96F8[i].unk10.vx -= D_801E96F8[i].unk10.vx >> 3;
                    D_801E96F8[i].unk10.vz -= D_801E96F8[i].unk10.vz >> 3;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0C >= 1 && arg0->unk0C <= FUNC_801B1C80_UNK_LIMIT_2) {
        for (i = 0; i < FUNC_801B1C80_UNK_COUNT_10; i++) {
            for (j = 0; j < D_801E96F8_COUNT && D_801E96F8[j].unk00; j++) {
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            particle = &D_801E96F8[j];
            particle->unk00 = D_801E96F8_UNK01;
            particle->unk04 = 0;
            particle->unk06 = rand() % 1280 + 2304;
            particle->unk08 = arg0->unk10;
            particle->unk08.vx += rand() % 400 - 200;
            particle->unk08.vz += rand() % 400 - 200;
            direction.vx = particle->unk08.vx - arg0->unk10.vx;
            direction.vy = 0;
            direction.vz = particle->unk08.vz - arg0->unk10.vz;
            VectorNormal(&direction, &direction);
            speed = rand() % 90 + 30;
            particle->unk10.vx = speed * direction.vx >> 12;
            particle->unk10.vy = 0;
            particle->unk10.vz = speed * direction.vz >> 12;
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < FUNC_801B1C80_UNK_LIMIT_16 || active) {
        return 0;
    }
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B204C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B21D0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B22D8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B2830);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B2CC8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3164);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B37B4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3A88);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3C50);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B3EC8);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4114);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B42B4);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4760);

static s32 func_801B4BA0(func_801B1C80_arg0 *arg0) {
    VECTOR direction;
    BattleSpritePrim *prim;
    D_801E96F8_Struct *particle;
    s32 i;
    s32 j;
    s32 active;
    s32 speed;
    s16 nextOffset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801E14F0;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    for (i = 0; i < D_801E96F8_COUNT; i++) {
        if (D_801E96F8[i].unk00 & D_801E96F8_UNK01) {
            prim->frame = D_801E96F8[i].unk04;
            func_800C96E4(&D_801E96F8[i].unk08, D_801E96F8[i].unk06, -(D_801E96F8[i].unk06 >> 4));
            D_801E937C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E937C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E96F8[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801E96F8[i].unk00 = 0;
                } else {
                    D_801E96F8[i].unk06 -= D_801E96F8[i].unk06 >> 5;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0C >= 0 && arg0->unk0C < FUNC_801B4BA0_UNK_LIMIT_7) {
        for (i = 0; i < FUNC_801B4BA0_UNK_COUNT_5; i++) {
            for (j = 0; j < D_801E96F8_COUNT && D_801E96F8[j].unk00; j++) {
            }
            if (j >= D_801E96F8_COUNT) {
                break;
            }
            particle = &D_801E96F8[j];
            particle->unk00 = D_801E96F8_UNK01;
            particle->unk04 = 0;
            particle->unk06 = rand() % 3584 + 2048;
            particle->unk08 = arg0->unk10;
            particle->unk08.vx += rand() % 1400 - 700;
            particle->unk08.vy += rand() % 1400 - 700;
            particle->unk08.vz += rand() % 1400 - 700;
            direction.vx = particle->unk08.vx - arg0->unk10.vx;
            direction.vy = particle->unk08.vy - arg0->unk10.vy;
            direction.vz = particle->unk08.vz - arg0->unk10.vz;
            VectorNormal(&direction, &direction);
            speed = rand() % 190 + 150;
            particle->unk10.vx = speed * direction.vx >> 12;
            particle->unk10.vy = speed * direction.vy >> 12;
            particle->unk10.vz = speed * direction.vz >> 12;
        }
    }
    arg0->unk0C++;
    if (arg0->unk0C < FUNC_801B4BA0_UNK_LIMIT_16 || active) {
        return 0;
    }
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B4FC0);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B53DC);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B5440);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B5550);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B556C);

INCLUDE_ASM("asm/ovl/effect_162/nonmatchings/effect_162", func_801B61C8);
