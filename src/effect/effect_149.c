/**
 * @file effect_149.c
 * @brief Ultima
 */
#include "common.h"
#include "character.h"
#include "effect.h"
#include "psxsdk/libc.h"

#define D_801DD608_VECTOR_COUNT 2

#define D_801DD5F4_COUNT 4

#define FUNC_801A1034_UNK_LIMIT_20 20
#define FUNC_801A1034_UNK_COUNT_2 2
#define FUNC_801A1034_UNK_LIMIT_24 24
#define FUNC_801A2BAC_UNK_LIMIT_50 50
#define FUNC_801A2BAC_UNK_LIMIT_16 16
#define FUNC_801A301C_UNK_LIMIT_16 16
#define FUNC_801A301C_UNK_LIMIT_51 51
#define FUNC_801A301C_UNK_COUNT_7 7


#define D_801DD614_FLAG_01 0x1
#define D_801DD614_FLAG_08 0x8

#define D_801DD614_COUNT 100

#define BATTLE_SLOT_FLAG_UNK800 0x800
#define BATTLE_SLOT_COUNT 7

typedef struct {
    /** 0x00 */ u8 unk00[12];
    /** 0x0C */ s16 unkC;
    /** 0x0E */ s16 unkE;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u16 unk1A;
    /** 0x1C */ u8 pad1C[8];
} func_801A1034_arg0;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ s16 unk4;
    /** 0x06 */ s16 unk6;
    /** 0x08 */ SVECTOR unk8;
    /** 0x10 */ SVECTOR unk10;
} D_801DD614_Struct;

typedef struct {
    /** 0x00 */ s32 unk0;
    /** 0x04 */ u8 pad4[20];
} D_801DF424_Struct;

extern BattleSpriteAnim D_801D59FC;
extern BattleSpriteAnim D_801D5C0C;
extern BattleSpriteAnim D_801D5E88;
extern s32 D_801DD5F4[D_801DD5F4_COUNT];
extern void *D_801DD608;
extern D_801DD614_Struct D_801DD614[D_801DD614_COUNT];
extern D_801DD614_Struct D_801DDF74[D_801DD614_COUNT];
extern s32 D_801DE8D4;
extern D_801DF424_Struct D_801DF424[BATTLE_SLOT_COUNT];

static s32 func_801A1034(func_801A1034_arg0 *arg0);
static s32 func_801A2BAC(func_801A1034_arg0 *arg0);
static s32 func_801A301C(func_801A1034_arg0 *arg0);
s32 func_801A34CC(func_801A1034_arg0 *arg0);
s32 func_801A3748(func_801A1034_arg0 *arg0);
static void func_801A39DC(s32 arg0, s32 arg1);
static void func_801A3AD0(s32 arg0, s32 arg1);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0130);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A015C);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0188);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A075C);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0788);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A0DC4);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1010);

static s32 func_801A1034(func_801A1034_arg0 *arg0) {
    BattleSpritePrim *prim;
    SVECTOR *pos;
    D_801DD614_Struct *particle;
    s32 activeCount;
    s32 i;
    s32 angle;
    s32 value;
    s16 nextOffset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    pos = func_800B3698(sizeof(SVECTOR) * D_801DD608_VECTOR_COUNT);
    prim->anim = &D_801D5C0C;
    prim->flags = 0;
    pos[0] = arg0->unk10;
    activeCount = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        particle = &D_801DD614[i];
        if (particle->unk0 & D_801DD614_FLAG_01) {
            prim->frame = particle->unk4 / 3;
            angle = particle->unk10.vx;
            value = particle->unk8.vx;
            pos[1].vx = pos[0].vx + (value * rcos(angle) >> 12);
            pos[1].vy = particle->unk8.vy + (particle->unk8.vz * rsin(angle * 2) >> 12);
            pos[1].vz = pos[0].vz + (value * rsin(angle) >> 12);
            func_800C96E4(&pos[1], particle->unk6, -(particle->unk6 >> 4));
            D_801DD608 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                particle->unk4++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    particle->unk0 = 0;
                } else {
                    particle->unk10.vx += particle->unk10.vz;
                    activeCount++;
                }
            }
        }
    }
    func_800B36B8(sizeof(SVECTOR) * D_801DD608_VECTOR_COUNT);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC <= FUNC_801A1034_UNK_LIMIT_20) {
        for (i = 0; i < FUNC_801A1034_UNK_COUNT_2; i++) {
            for (value = 0; value < D_801DD614_COUNT; value++) {
                if (D_801DD614[value].unk0 == 0) {
                    break;
                }
            }
            if (value >= D_801DD614_COUNT) {
                break;
            }
            particle = &D_801DD614[value];
            particle->unk0 = D_801DD614_FLAG_01;
            particle->unk4 = 0;
            particle->unk6 = rand() % 1280 + 768;
            particle->unk8.vx = rand() % 5000 + 900;
            particle->unk8.vy = -(rand() % 2000 + 300);
            particle->unk8.vz = rand() % 300 + 30;
            particle->unk10.vx = rand() % ONE;
            particle->unk10.vy = 0;
            particle->unk10.vz = rand() % 30 + 10;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < FUNC_801A1034_UNK_LIMIT_24 || activeCount != 0) {
        return 0;
    }
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1470);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1A38);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A1F84);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A2504);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A26B4);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A28EC);

static s32 func_801A2BAC(func_801A1034_arg0 *arg0) {
    BattleSpritePrim *prim;
    D_801DD614_Struct *particle;
    s32 activeCount;
    s32 i;
    s32 j;
    s32 count;
    s32 baseRadius;
    s32 length;
    s32 angle;
    VECTOR direction;
    s16 nextOffset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D59FC;
    prim->flags = 0;
    activeCount = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DD614[i].unk0 & D_801DD614_FLAG_08) {
            prim->frame = D_801DD614[i].unk4;
            func_800C96E4(&D_801DD614[i].unk8, D_801DD614[i].unk6, -(D_801DD614[i].unk6 >> 4));
            D_801DD608 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DD614[i].unk4++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801DD614[i].unk0 = 0;
                } else {
                    activeCount++;
                    D_801DD614[i].unk8.vx += D_801DD614[i].unk10.vx;
                    D_801DD614[i].unk8.vy += D_801DD614[i].unk10.vy;
                    D_801DD614[i].unk8.vz += D_801DD614[i].unk10.vz;
                    D_801DD614[i].unk10.vx -= D_801DD614[i].unk10.vx >> 4;
                    D_801DD614[i].unk10.vy -= D_801DD614[i].unk10.vy >> 3;
                    D_801DD614[i].unk10.vz -= D_801DD614[i].unk10.vz >> 4;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC <= FUNC_801A2BAC_UNK_LIMIT_50) {
        baseRadius = D_801DE8D4 * 1025 >> 12;
        count = arg0->unkC / 14 + 5;
        for (i = 0; i < count; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DD614[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            particle = &D_801DD614[j];
            particle->unk0 = D_801DD614_FLAG_08;
            particle->unk4 = 0;
            particle->unk6 = rand() % 2048 + 2048 + arg0->unkC * 32;
            angle = rand() % ONE;
            direction.vx = rcos(angle);
            direction.vz = rsin(angle);
            length = baseRadius + rand() % 400 - 200;
            particle->unk8 = arg0->unk10;
            particle->unk8.vx += length * direction.vx >> 12;
            particle->unk8.vz += length * direction.vz >> 12;
            length = rand() % 100 + 80;
            particle->unk10.vx = length * direction.vx >> 12;
            particle->unk10.vy = -(rand() % 80 + 50);
            particle->unk10.vz = length * direction.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < FUNC_801A2BAC_UNK_LIMIT_16 || activeCount != 0) {
        return 0;
    }
    return 2;
}

static s32 func_801A301C(func_801A1034_arg0 *arg0) {
    BattleSpritePrim *prim;
    D_801DD614_Struct *particle;
    s32 activeCount;
    s32 i;
    s32 j;
    s32 baseRadius;
    s32 length;
    s32 angle;
    VECTOR direction;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801D5E88;
    prim->clutRow[1] = 0;
    prim->flags = BATTLE_SPRITE_FLAG_KEEP_CLUT1;
    activeCount = 0;
    for (i = 0; i < D_801DD614_COUNT; i++) {
        if (D_801DDF74[i].unk0 & D_801DD614_FLAG_01) {
            prim->frame = D_801DDF74[i].unk4 << 1;
            func_800C96E4(&D_801DDF74[i].unk8, D_801DDF74[i].unk6, -(D_801DDF74[i].unk6 >> 4));
            D_801DD608 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801DD608);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801DDF74[i].unk4++;
                if (D_801DDF74[i].unk4 >= FUNC_801A301C_UNK_LIMIT_16) {
                    D_801DDF74[i].unk0 = 0;
                } else {
                    activeCount++;
                    D_801DDF74[i].unk8.vx += D_801DDF74[i].unk10.vx;
                    D_801DDF74[i].unk8.vy += D_801DDF74[i].unk10.vy;
                    D_801DDF74[i].unk8.vz += D_801DDF74[i].unk10.vz;
                    D_801DDF74[i].unk10.vx -= D_801DDF74[i].unk10.vx >> 2;
                    D_801DDF74[i].unk10.vy -= D_801DDF74[i].unk10.vy >> 3;
                    D_801DDF74[i].unk10.vz -= D_801DDF74[i].unk10.vz >> 2;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unkC >= 0 && arg0->unkC <= FUNC_801A301C_UNK_LIMIT_51) {
        baseRadius = D_801DE8D4 * 1025 >> 12;
        for (i = 0; i < FUNC_801A301C_UNK_COUNT_7; i++) {
            for (j = 0; j < D_801DD614_COUNT; j++) {
                if (D_801DDF74[j].unk0 == 0) {
                    break;
                }
            }
            if (j >= D_801DD614_COUNT) {
                break;
            }
            particle = &D_801DDF74[j];
            particle->unk0 = D_801DD614_FLAG_01;
            particle->unk4 = 0;
            particle->unk6 = rand() % 2048 + 2560 + (arg0->unkC << 2);
            angle = rand() % ONE;
            direction.vx = rcos(angle);
            direction.vz = rsin(angle);
            length = baseRadius + rand() % 600 - 150;
            particle->unk8 = arg0->unk10;
            particle->unk8.vx += length * direction.vx >> 12;
            particle->unk8.vz += length * direction.vz >> 12;
            length = rand() % 360 + 310;
            particle->unk10.vx = length * direction.vx >> 12;
            particle->unk10.vy = -(rand() % 170 + 160);
            particle->unk10.vz = length * direction.vz >> 12;
        }
    }
    arg0->unkC++;
    if (arg0->unkC < FUNC_801A301C_UNK_LIMIT_16 || activeCount != 0) {
        return 0;
    }
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3468);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3498);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A34CC);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3748);

static void func_801A39DC(s32 arg0, s32 arg1) {
    func_801A1034_arg0 *task;
    s32 i;
    s32 start;
    s32 end;

    if (arg1 >= PARTY_SLOT_COUNT) {
        start = 0;
        end = PARTY_SLOT_COUNT;
    } else {
        start = PARTY_SLOT_COUNT;
        end = BATTLE_SLOT_COUNT;
    }
    for (i = start; i < end; i++) {
        if (D_801DF424[i].unk0 != 0) {
            task = func_800B2A84(&D_801DD5F4, func_801A34CC);
            task->unkC = 0;
            task->unkE = i;
            task->unk18 = arg0;
            task->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

static void func_801A3AD0(s32 arg0, s32 arg1) {
    func_801A1034_arg0 *task;
    s32 i;
    s32 start;
    s32 end;

    if (arg1 >= PARTY_SLOT_COUNT) {
        start = 0;
        end = PARTY_SLOT_COUNT;
    } else {
        start = PARTY_SLOT_COUNT;
        end = BATTLE_SLOT_COUNT;
    }
    for (i = start; i < end; i++) {
        if (!(D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK02) || (D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK04)) {
            D_801DF424[i].unk0 = 0;
        } else {
            D_801DF424[i].unk0 = 1;
            task = func_800B2A84(&D_801DD5F4, func_801A3748);
            task->unkC = 0;
            task->unkE = i;
            task->unk18 = arg0;
            task->unk1A = D_800EF2D0[i].flags & BATTLE_SLOT_FLAG_UNK800;
        }
    }
}

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3BE0);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A3D74);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A4540);

INCLUDE_ASM("asm/ovl/effect_149/nonmatchings/effect_149", func_801A4598);
