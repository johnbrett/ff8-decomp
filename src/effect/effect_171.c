/**
 * @file effect_171.c
 * @brief Poison Gas
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object8.h"
#include "battle/bc_object9.h"
#include "battle/bc_object15.h"
#include "psxsdk/libc.h"

#define FUNC_801A1160_UNK_LIMIT_17 17
#define FUNC_801A1160_UNK_COUNT_2 2
#define FUNC_801A1160_UNK_LIMIT_4 4
#define FUNC_801A1720_UNK_LIMIT_17 17
#define FUNC_801A1720_UNK_COUNT_2 2
#define FUNC_801A1720_UNK_LIMIT_4 4

#define D_801CE5C8_COUNT 8

#define PARTICLE_COUNT 100

typedef struct {
    /** 0x00 */ u8 unk00[12];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
} func_801A1160_arg0;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ SVECTOR unk10;
} D_801CF468_entry;

static s32 func_801A1160(func_801A1160_arg0 *arg0);
static s32 func_801A1720(func_801A1160_arg0 *arg0);

extern BattleSpriteAnim D_801CB060;
extern SVECTOR D_801CE5C8[D_801CE5C8_COUNT];
extern s32 D_801CE610;
extern void *D_801CF45C;
extern D_801CF468_entry D_801CF468[PARTICLE_COUNT];
extern D_801CF468_entry D_801CFDC8[PARTICLE_COUNT];

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0124);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0848);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0B14);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0D60);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A0FF4);

static s32 func_801A1160(func_801A1160_arg0 *arg0) {
    SVECTOR start;
    SVECTOR end;
    VECTOR direction;
    BattleSpritePrim *prim;
    D_801CF468_entry *particle;
    s32 i;
    s32 j;
    s32 active;
    s32 speed;
    s16 nextOffset;
    u16 frame;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CB060;
    prim->flags = 0;
    for (i = 0; i < PARTICLE_COUNT; i++) {
        particle = &D_801CF468[i];
        if (particle->unk00 & arg0->unk0E) {
            prim->frame = particle->unk04 >> 1;
            func_800C96E4(&D_801CF468[i].unk08, particle->unk06, -(particle->unk06 >> 4));
            D_801CF45C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF45C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                particle->unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    particle->unk00 = 0;
                } else {
                    particle->unk06 += particle->unk06 >> 5;
                    particle->unk08.vx += particle->unk10.vx;
                    particle->unk08.vy += particle->unk10.vy;
                    particle->unk08.vz += particle->unk10.vz;
                    particle->unk10.vx -= particle->unk10.vx >> 5;
                    particle->unk10.vy -= particle->unk10.vy >> 5;
                    particle->unk10.vz -= particle->unk10.vz >> 5;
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
    if (frame < FUNC_801A1160_UNK_LIMIT_17) {
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &D_801CE5C8[arg0->unk18], &start);
        end = D_801CE5C8[arg0->unk18 + 1];
        end.vx += end.vx / 32 * arg0->unk0C;
        end.vz += end.vz / 10 * arg0->unk0C;
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &end, &end);
        start.vx += arg0->unk10.vx;
        start.vy += arg0->unk10.vy;
        start.vz += arg0->unk10.vz;
        end.vx += arg0->unk10.vx;
        end.vy += arg0->unk10.vy;
        end.vz += arg0->unk10.vz;
        direction.vx = end.vx - start.vx;
        direction.vy = end.vy - start.vy;
        direction.vz = end.vz - start.vz;
        VectorNormal(&direction, &direction);

        for (i = 0; i < FUNC_801A1160_UNK_COUNT_2; i++) {
            for (j = 0; j < PARTICLE_COUNT; j++) {
                if (!D_801CF468[j].unk00) {
                    break;
                }
            }
            if (j >= PARTICLE_COUNT) {
                break;
            }
            particle = &D_801CF468[j];
            particle->unk00 = arg0->unk0E;
            particle->unk04 = 0;
            particle->unk06 = rand() % 1024 + 1664;
            particle->unk08 = start;
            speed = rand() % 95 + 40;
            particle->unk10.vx = (speed * direction.vx >> 12) + (rand() % 40 - 20);
            particle->unk10.vy = (speed * direction.vy >> 12) + (rand() % 40 - 20);
            particle->unk10.vz = (speed * direction.vz >> 12) + (rand() % 40 - 20);
        }
    }
    if (++arg0->unk0C < FUNC_801A1160_UNK_LIMIT_4 || active) {
        return 0;
    }
    return 2;
}

static s32 func_801A1720(func_801A1160_arg0 *arg0) {
    SVECTOR start;
    SVECTOR end;
    VECTOR direction;
    BattleSpritePrim *prim;
    D_801CF468_entry *particle;
    s32 i;
    s32 j;
    s32 active;
    s32 speed;
    s16 nextOffset;
    u16 frame;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    active = 0;
    prim->anim = &D_801CB060;
    prim->flags = 0;
    for (i = 0; i < PARTICLE_COUNT; i++) {
        particle = &D_801CFDC8[i];
        if (particle->unk00 & arg0->unk0E) {
            prim->frame = particle->unk04;
            func_800C96E4(&D_801CFDC8[i].unk08, particle->unk06, -(particle->unk06 >> 4));
            D_801CF45C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CF45C);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                particle->unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    particle->unk00 = 0;
                } else {
                    particle->unk06 += particle->unk06 >> 5;
                    particle->unk08.vx += particle->unk10.vx;
                    particle->unk08.vy += particle->unk10.vy;
                    particle->unk08.vz += particle->unk10.vz;
                    particle->unk10.vx -= particle->unk10.vx >> 5;
                    particle->unk10.vy -= particle->unk10.vy >> 5;
                    particle->unk10.vz -= particle->unk10.vz >> 5;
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
    if (frame < FUNC_801A1720_UNK_LIMIT_17) {
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &D_801CE5C8[arg0->unk18], &start);
        ApplyMatrixSV(&D_800EF2D0[D_801CE610].mtx, &D_801CE5C8[arg0->unk18 + 1], &end);
        start.vx += arg0->unk10.vx;
        start.vy += arg0->unk10.vy;
        start.vz += arg0->unk10.vz;
        end.vx += arg0->unk10.vx;
        end.vy += arg0->unk10.vy;
        end.vz += arg0->unk10.vz;
        direction.vx = end.vx - start.vx;
        direction.vy = end.vy - start.vy;
        direction.vz = end.vz - start.vz;
        VectorNormal(&direction, &direction);

        for (i = 0; i < FUNC_801A1720_UNK_COUNT_2; i++) {
            for (j = 0; j < PARTICLE_COUNT; j++) {
                if (!D_801CFDC8[j].unk00) {
                    break;
                }
            }
            if (j >= PARTICLE_COUNT) {
                break;
            }
            particle = &D_801CFDC8[j];
            particle->unk00 = arg0->unk0E;
            particle->unk04 = 0;
            particle->unk06 = rand() % 1024 + 1664;
            particle->unk08 = start;
            speed = rand() % 95 + 40;
            particle->unk10.vx = (speed * direction.vx >> 12) + (rand() % 80 - 40);
            particle->unk10.vy = (speed * direction.vy >> 12) + (rand() % 60 - 30);
            particle->unk10.vz = (speed * direction.vz >> 12) + (rand() % 80 - 40);
        }
    }
    if (++arg0->unk0C < FUNC_801A1720_UNK_LIMIT_4 || active) {
        return 0;
    }
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1C54);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A1E0C);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A2130);

INCLUDE_ASM("asm/ovl/effect_171/nonmatchings/effect_171", func_801A2574);
