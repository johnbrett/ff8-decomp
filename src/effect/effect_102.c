/**
 * @file effect_102.c
 * @brief Thundara
 */
#include "common.h"
#include "effect.h"
#include "battle/bc_object16.h"

#define EFFECT_102_PRIM_BUFFER_SIZE 32768
#define EFFECT_102_TASK_FLAG_UNK01 0x1
#define EFFECT_102_PRIM_FLAG_UNK01 0x1
#define EFFECT_102_PRIM_FLAG_UNK02 0x2
#define EFFECT_102_PRIM_FLAG_UNK10 0x10
#define EFFECT_102_PRIM_FLAG_UNK20 0x20
#define EFFECT_102_PRIM_FLAG_UNK40 0x40
#define EFFECT_102_PRIM_FLAG_UNK80 0x80
#define EFFECT_102_TASK_COUNT 3

typedef struct {
    /** 0x00 */ void *unk00;
    /** 0x04 */ void *unk04;
    /** 0x08 */ void *unk08;
    /** 0x0C */ u16 unk0C;
    /** 0x0E */ u16 unk0E;
} func_800B2A00_arg0;

typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ u8 unk02;
    /** 0x03 */ u8 unk03;
    /** 0x04 */ s32 unk04;
} func_801A0FF0_unk0C;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ func_801A0FF0_unk0C unk0C;
} func_801A0FF0_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 unk0E;
    /** 0x0F */ u8 unk0F;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ SVECTOR unk18;
    /** 0x20 */ SVECTOR unk20;
    /** 0x28 */ s16 unk28;
    /** 0x2A */ s16 unk2A;
} func_801A016C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 pad0E[0x10 - 0xE];
    /** 0x10 */ SVECTOR unk10;
} func_801A0320_arg0;

typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ s16 unk02;
    /** 0x04 */ BattleEffectSlot *unk04;
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ func_801A016C_arg0 *unk10[20];
} func_801A0764_unk0C;

typedef struct {
    /** 0x00 */ u16 unk00;
    /** 0x02 */ u8 pad02[0xC - 0x2];
    /** 0x0C */ func_801A0764_unk0C unk0C;
} func_801A0764_arg0;

extern u8 D_801A1364[];
extern BattleSpriteAnim D_801C9F84;
extern BattleSpriteAnim D_801CAA68;
extern s32 D_801CB8F4[];
extern s32 D_801CBFDC[];
extern s32 D_801CC6C4[];
extern u8 D_801CCDAC[];
extern func_800B2A00_arg0 D_801CD558;
extern func_800B2A00_arg0 D_801CD568;
extern func_800B2A00_arg0 D_801CD578;
extern func_800B2A00_arg0 D_801CD588;
extern EffectAnimSet *D_801CD59C;
extern func_801A0FF0_arg0 D_801CD5AC;
extern func_801A0764_arg0 D_801CD5CC[EFFECT_102_TASK_COUNT];
extern func_801A016C_arg0 D_801CD71C[60];
extern func_801A0320_arg0 D_801CE16C[32];
extern u8 *D_801CE46C;
extern u8 *D_801CE470;

void func_801A0020(void *arg0, s32 arg1, s32 arg2);
s32 func_801A0764(func_801A0764_arg0 *arg0);
static void func_801A0044(s16 arg0, MATRIX *arg1, s16 arg2);
static s32 func_801A016C(func_801A016C_arg0 *arg0);
static s32 func_801A0320(func_801A0320_arg0 *arg0);
static s32 func_801A03CC(SVECTOR *arg0, s16 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, s32 arg6);
static s32 func_801A0508(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, s32 arg6);
static s32 func_801A0644(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, s32 arg6);
static inline void func_801A0FF0_inline(func_801A0FF0_arg0 *arg0);
static s32 func_801A0FF0(func_801A0FF0_arg0 *arg0);
static void *func_801A1258(EffectAnimSet *arg0);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102", func_801A0020);

static void func_801A0044(s16 arg0, MATRIX *arg1, s16 arg2) {
    s32 sin;
    s32 cos;

    sin = rsin(arg0) * arg2 >> 12;
    cos = rcos(arg0) * arg2 >> 12;
    arg1->m[0][0] = arg2;
    arg1->m[0][1] = 0;
    arg1->m[0][2] = 0;
    arg1->m[1][0] = 0;
    arg1->m[1][1] = cos;
    arg1->m[1][2] = -sin;
    arg1->m[2][0] = 0;
    arg1->m[2][1] = sin;
    arg1->m[2][2] = cos;
}

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102", func_801A00E4);

static s32 func_801A016C(func_801A016C_arg0 *arg0) {
    BattleSpritePrim *prim;

    if (arg0->unk0C >= arg0->unk0E) {
        prim = func_800B3698(sizeof(BattleSpritePrim));
        func_800C96E4(&arg0->unk10, ONE, -ONE / 4);
        prim->anim = &D_801CAA68;
        prim->frame = arg0->unk0F % 20;
        prim->colour.r = prim->colour.g = prim->colour.b = arg0->unk28;
        prim->flags = BATTLE_SPRITE_FLAG_COLOUR;
        D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
        func_800B36B8(sizeof(BattleSpritePrim));
        arg0->unk0F++;
        arg0->unk18.vx += arg0->unk20.vx;
        arg0->unk18.vy += arg0->unk20.vy;
        arg0->unk18.vz += arg0->unk20.vz;
        arg0->unk10.vx += arg0->unk18.vx >> 4;
        arg0->unk10.vy += arg0->unk18.vy >> 4;
        arg0->unk10.vz += arg0->unk18.vz >> 4;
        arg0->unk28 += arg0->unk2A;
        if (arg0->unk28 < 0) {
            arg0->unk28 = 0;
        } else if (arg0->unk28 > 128) {
            arg0->unk28 = 128;
        }
    }
    arg0->unk0C++;
    return (arg0->unk0C > 31) * 2;
}

static s32 func_801A0320(func_801A0320_arg0 *arg0) {
    BattleSpritePrim *prim;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    func_800C96E4(&arg0->unk10, ONE * 3 / 4, -ONE * 3 / 16);
    prim->anim = &D_801C9F84;
    prim->frame = arg0->unk0C & 0x7;
    prim->flags = 0;
    D_801CE46C = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801CE46C);
    func_800B36B8(sizeof(BattleSpritePrim));
    arg0->unk0C++;
    return (arg0->unk0C > 7) * 2;
}

static s32 func_801A03CC(SVECTOR *arg0, s16 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, s32 arg6) {
    MATRIX matrix;
    BattleEffectPrim *prim;
    s32 progress;
    s32 depth;

    progress = arg2 * ONE / arg3;
    prim = func_800B3698(sizeof(BattleEffectPrim));
    func_801A0044(arg1, &matrix, rsin(progress >> 2));
    matrix.t[0] = arg0->vx;
    matrix.t[1] = arg0->vy;
    matrix.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    prim->dispatch = D_801CB8F4;
    prim->bgR = prim->bgG = prim->bgB = 0;
    if (progress < ONE / 4) {
        prim->depth = 0;
    } else {
        depth = (progress - ONE / 4) / 3 - ONE / 4;
        prim->depth = progress + depth;
    }
    prim->flags = EFFECT_102_PRIM_FLAG_UNK01 | EFFECT_102_PRIM_FLAG_UNK02 | EFFECT_102_PRIM_FLAG_UNK10 |
                  EFFECT_102_PRIM_FLAG_UNK20 | EFFECT_102_PRIM_FLAG_UNK40 | EFFECT_102_PRIM_FLAG_UNK80;
    arg6 = func_800CBC68(prim, arg4, arg5, arg6);
    func_800B36B8(sizeof(BattleEffectPrim));
    return arg6;
}

static s32 func_801A0508(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, s32 arg6) {
    MATRIX matrix;
    BattleEffectPrim *prim;
    s32 sin;
    s32 head;

    sin = rsin(arg2 * (ONE / 4) / arg3);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    matrix.m[0][0] = (sin >> 2) + 512;
    matrix.m[0][1] = 0;
    matrix.m[0][2] = 0;
    matrix.m[1][0] = 0;
    matrix.m[1][1] = sin * 2 - (sin >> 2) - (sin >> 3) + 256;
    matrix.m[1][2] = 0;
    matrix.m[2][0] = 0;
    matrix.m[2][1] = 0;
    matrix.m[2][2] = (sin >> 2) + 512;
    matrix.t[0] = arg0->vx;
    matrix.t[1] = arg1;
    matrix.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    prim->dispatch = D_801CBFDC;
    prim->bgR = prim->bgG = prim->bgB = 0;
    prim->depth = sin;
    prim->flags = EFFECT_102_PRIM_FLAG_UNK01 | EFFECT_102_PRIM_FLAG_UNK02 | EFFECT_102_PRIM_FLAG_UNK10 |
                  EFFECT_102_PRIM_FLAG_UNK20 | EFFECT_102_PRIM_FLAG_UNK40 | EFFECT_102_PRIM_FLAG_UNK80;
    head = func_800CBC68(prim, arg4, arg5, arg6);
    func_800B36B8(sizeof(BattleEffectPrim));
    return head;
}

static s32 func_801A0644(SVECTOR *arg0, s32 arg1, s32 arg2, s32 arg3, u32 *arg4, s32 arg5, s32 arg6) {
    MATRIX matrix;
    BattleEffectPrim *prim;
    s32 sin;
    s32 head;

    sin = rsin(arg2 * (ONE / 4) / arg3);
    prim = func_800B3698(sizeof(BattleEffectPrim));
    matrix.m[0][0] = sin;
    matrix.m[0][1] = 0;
    matrix.m[0][2] = 0;
    matrix.m[1][0] = 0;
    matrix.m[1][1] = sin;
    matrix.m[1][2] = 0;
    matrix.m[2][0] = 0;
    matrix.m[2][1] = 0;
    matrix.m[2][2] = sin;
    matrix.t[0] = arg0->vx;
    matrix.t[1] = arg1;
    matrix.t[2] = arg0->vz;
    CompMatrix(&D_800F02C8, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    prim->dispatch = D_801CC6C4;
    prim->bgR = prim->bgG = prim->bgB = 0;
    prim->depth = sin;
    prim->flags = EFFECT_102_PRIM_FLAG_UNK01 | EFFECT_102_PRIM_FLAG_UNK02 | EFFECT_102_PRIM_FLAG_UNK10 |
                  EFFECT_102_PRIM_FLAG_UNK20 | EFFECT_102_PRIM_FLAG_UNK40 | EFFECT_102_PRIM_FLAG_UNK80;
    head = func_800CBC68(prim, arg4, arg5, arg6);
    func_800B36B8(sizeof(BattleEffectPrim));
    return head;
}

INCLUDE_ASM("asm/ovl/effect_102/nonmatchings/effect_102", func_801A0764);

static inline void func_801A0FF0_inline(func_801A0FF0_arg0 *arg0) {
    func_801A0764_arg0 *task;
    BattleEffectSlot *slot;
    s32 i;

    slot = &D_800EF2D0[D_801CD59C->anims[arg0->unk0C.unk02].parts->unk000];
    for (i = 0, task = D_801CD5CC; i < EFFECT_102_TASK_COUNT; i++, task++) {
        if ((task->unk00 & EFFECT_102_TASK_FLAG_UNK01) && task->unk0C.unk04 == slot && task->unk0C.unk00 < 27) {
            arg0->unk0C.unk00 = 0;
            return;
        }
    }
    task = func_800B2A84(&D_801CD568, func_801A0764);
    func_801A0020(&task->unk0C, 0, sizeof(func_801A0764_unk0C) / sizeof(s32));
    task->unk0C.unk02 = arg0->unk0C.unk02;
    task->unk0C.unk04 = &D_800EF2D0[D_801CD59C->anims[task->unk0C.unk02].parts->unk000];
    func_800B3960(task->unk0C.unk04, 241, 0, &task->unk0C.unk08);
    arg0->unk0C.unk02++;
}

static s32 func_801A0FF0(func_801A0FF0_arg0 *arg0) {
    s32 count0;
    s32 count1;
    s32 count2;

    if (arg0->unk0C.unk03 == 0) {
        arg0->unk0C.unk03 = 1;
        return 0;
    }
    if (arg0->unk0C.unk04 != 0) {
        arg0->unk0C.unk04 = 0;
        D_801CE46C = D_801CE470;
    } else {
        arg0->unk0C.unk04 = 1;
        D_801CE46C = &D_801CE470[EFFECT_102_PRIM_BUFFER_SIZE];
    }
    if (arg0->unk0C.unk00 == 0 && arg0->unk0C.unk02 <= D_801CD59C->anims->unk011) {
        func_801A0FF0_inline(arg0);
    }
    count0 = func_800B2B68(&D_801CD568);
    count1 = func_800B2B68(&D_801CD578);
    count2 = func_800B2B68(&D_801CD588);
    if (count0 == 0 && count1 == 0 && count2 == 0) {
        return 2;
    }
    arg0->unk0C.unk00++;
    if (arg0->unk0C.unk00 >= 15) {
        arg0->unk0C.unk00 = 0;
    }
    return 0;
}

static void *func_801A1258(EffectAnimSet *arg0) {
    func_801A0FF0_arg0 *task;

    D_801CE470 = D_801A1364;
    D_801CD59C = arg0;
    func_800B2A00(&D_801CD558, &D_801CD5AC, sizeof(func_801A0FF0_arg0), 1);
    task = func_800B2A84(&D_801CD558, func_801A0FF0);
    func_801A0020(&task->unk0C, 0, sizeof(func_801A0FF0_unk0C) / sizeof(s32));
    func_800B2A00(&D_801CD568, D_801CD5CC, sizeof(func_801A0764_arg0), EFFECT_102_TASK_COUNT);
    func_800B2A00(&D_801CD578, D_801CD71C, sizeof(func_801A016C_arg0), 60);
    func_800B2A00(&D_801CD588, D_801CE16C, sizeof(func_801A0320_arg0), 32);
    if (!(arg0->flags & EFFECT_ANIMSET_FLAG_LOADED)) {
        func_800C3BE0(D_801CCDAC);
        func_800BB084(D_801A1364);
    }
    return &D_801CD558;
}
