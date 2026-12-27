/**
 * @file effect_190.c
 * @brief Chain Gun
 */
#include "common.h"
#include "effect.h"
#include "psxsdk/libc.h"

#define EFFECT_190_ENTRY_COUNT 48

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ u8 pad20[0x24 - 0x20];
} func_801A0880_arg0;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s32 unk04;
    /** 0x08 */ SVECTOR unk08;
} D_801C5E78_entry;

extern BattleSpriteAnim D_801B2E04;
extern EffectAnimSet *D_801B3D58;
extern s32 D_801B3D5C;
extern s32 D_801B3D60;
extern u8 D_801B4B98[16];
extern u8 *D_801C4BA8;
extern D_801C5E78_entry D_801C5E78[EFFECT_190_ENTRY_COUNT];

s32 func_801A0710(func_801A0880_arg0 *arg0);
s32 func_801A0948(func_801A0880_arg0 *arg0);
s32 func_801A0EAC(func_801A0880_arg0 *arg0);
s32 func_801A105C(func_801A0880_arg0 *arg0);
static s32 func_801A0880(func_801A0880_arg0 *arg0);
static s32 func_801A0D14(func_801A0880_arg0 *arg0);
static s32 func_801A152C(func_801A0880_arg0 *arg0);
static void func_801A1850(s32 arg0, s32 arg1, s32 arg2);
static void func_801A19F0(s32 arg0, s32 arg1, SVECTOR *arg2, SVECTOR *arg3);
static void func_801A1B0C(void);

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A0114);

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A02A4);

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A0710);

static s32 func_801A0880(func_801A0880_arg0 *arg0) {
    BattleSpritePrim *prim;
    s16 frame;

    func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 3));
    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801B2E04;
    prim->frame = arg0->unk0C;
    prim->flags = 0;
    D_801C4BA8 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801C4BA8);
    func_800B36B8(sizeof(BattleSpritePrim));
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    frame = arg0->unk0C + 1;
    arg0->unk0C = frame;
    return (frame > 15) * 2;
}

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A0948);

static s32 func_801A0D14(func_801A0880_arg0 *arg0) {
    func_801A0880_arg0 *task;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0E > 0) {
        arg0->unk0E--;
        return 0;
    }
    task = func_800B2A84(D_801B4B98, func_801A0710);
    task->unk0C = 0;
    task->unk10 = arg0->unk10;
    task->unk18 = rand() % (ONE / 2);
    task->unk1C = 1024;
    task->unk1E = 256;
    task = func_800B2A84(D_801B4B98, func_801A0880);
    task->unk0C = 0;
    task->unk10 = arg0->unk10;
    task->unk10.vy = -200;
    task->unk1C = rand() % 2304 + 3072;
    task = func_800B2A84(D_801B4B98, func_801A0948);
    task->unk0C = 0;
    task->unk0E = arg0->unk18;
    task->unk10 = arg0->unk10;
    return 2;
}

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A0EAC);

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A105C);

static s32 func_801A152C(func_801A0880_arg0 *arg0) {
    VECTOR dir;
    func_801A0880_arg0 *first;
    func_801A0880_arg0 *task;
    s32 distance;

    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (arg0->unk0E > 0) {
        arg0->unk0E--;
        return 0;
    }
    dir.vx = rand() % ONE - ONE / 2;
    dir.vy = 0;
    dir.vz = -(rand() % (ONE / 2));
    ApplyMatrixLV(&D_800EF2D0[D_801B3D5C].mtx, &dir, &dir);
    VectorNormal(&dir, &dir);
    distance = rand() % 210 + 60;
    first = func_800B2A84(D_801B4B98, func_801A0EAC);
    first->unk0C = 0;
    first->unk10.vx = arg0->unk10.vx + (distance * dir.vx >> 12);
    first->unk10.vy = arg0->unk10.vy;
    first->unk10.vz = arg0->unk10.vz + (distance * dir.vz >> 12);
    first->unk18 = D_800EF2D0[D_801B3D60].facing + ONE / 2;
    first->unk1A = rand() % (ONE / 2);
    first->unk1C = rand() % 864 + 1088;
    first->unk1E = first->unk1C / 4;
    task = func_800B2A84(D_801B4B98, func_801A0880);
    task->unk0C = 0;
    task->unk10 = first->unk10;
    task->unk1C = rand() % 3072 + 4352;
    task = func_800B2A84(D_801B4B98, func_801A105C);
    task->unk0C = 0;
    task->unk0E = arg0->unk18;
    task->unk10 = first->unk10;
    return 2;
}

static void func_801A1850(s32 arg0, s32 arg1, s32 arg2) {
    s32 joint;
    s32 i;

    for (i = arg0; i < arg0 + arg1; i++) {
        D_801C5E78[i].unk00 = 1;
        if ((i & 1) || (rand() & 1)) {
            D_801C5E78[i].unk04 = arg2;
            joint = D_800EF2D0[arg2].mesh->skeleton->count;
            if (joint != 0) {
                joint = rand() % joint;
            }
            func_800B3960(&D_800EF2D0[arg2], joint, rand() % ONE, &D_801C5E78[i].unk08);
        } else {
            D_801C5E78[i].unk04 = -1;
            D_801C5E78[i].unk08 = D_800EF2D0[arg2].pos;
        }
    }
}

static void func_801A19F0(s32 arg0, s32 arg1, SVECTOR *arg2, SVECTOR *arg3) {
    SVECTOR step;
    s32 i;
    s32 j;

    j = arg1 + 1;
    step.vx = (arg3->vx - arg2->vx) / j;
    step.vz = (arg3->vz - arg2->vz) / j;
    for (i = arg0, j = 1; i < arg0 + arg1; i++, j++) {
        D_801C5E78[i].unk00 = 1;
        D_801C5E78[i].unk04 = -1;
        D_801C5E78[i].unk08.vx = arg2->vx + step.vx * j;
        D_801C5E78[i].unk08.vy = 0;
        D_801C5E78[i].unk08.vz = arg2->vz + step.vz * j;
    }
}

static void func_801A1B0C(void) {
    SVECTOR mid;
    s32 a;
    s32 b;
    s32 c;
    s32 i;

    for (i = 0; i < EFFECT_190_ENTRY_COUNT; i++) {
        D_801C5E78[i].unk00 = 0;
    }
    switch (D_801B3D58->anims->unk010) {
    case 1:
        func_801A1850(0, 12, D_801B3D58->anims->parts[0].unk000);
        break;
    case 2:
        a = D_801B3D58->anims->parts[0].unk000;
        b = D_801B3D58->anims->parts[1].unk000;
        if (b < a) {
            b ^= a;
            a ^= b;
            b ^= a;
        }
        switch ((1 << a) | (1 << b)) {
        case (1 << 0) | (1 << 1):
            func_801A1850(0, 5, b);
            func_801A19F0(5, 2, &D_800EF2D0[b].pos, &D_800EF2D0[a].pos);
            func_801A1850(7, 5, a);
            break;
        case (1 << 0) | (1 << 2):
            mid.vx = (D_800EF2D0[b].pos.vx + D_800EF2D0[a].pos.vx) / 2;
            mid.vy = 0;
            mid.vz = (D_800EF2D0[b].pos.vz + D_800EF2D0[a].pos.vz) / 2;
            func_801A19F0(0, 2, &mid, &D_800EF2D0[b].pos);
            func_801A1850(2, 3, b);
            func_801A19F0(5, 4, &D_800EF2D0[b].pos, &D_800EF2D0[a].pos);
            func_801A1850(9, 3, a);
            break;
        case (1 << 1) | (1 << 2):
            func_801A1850(0, 2, a);
            func_801A19F0(2, 2, &D_800EF2D0[a].pos, &D_800EF2D0[b].pos);
            func_801A1850(4, 3, b);
            func_801A19F0(7, 2, &D_800EF2D0[b].pos, &D_800EF2D0[a].pos);
            func_801A1850(9, 3, a);
            break;
        }
    case 3:
        a = D_801B3D58->anims->parts[0].unk000;
        b = D_801B3D58->anims->parts[1].unk000;
        c = D_801B3D58->anims->parts[2].unk000;
        if (b < a) {
            b ^= a;
            a ^= b;
            b ^= a;
        }
        if (c < b) {
            c ^= b;
            b ^= c;
            c ^= b;
        }
        if (b < a) {
            b ^= a;
            a ^= b;
            b ^= a;
        }
        func_801A1850(0, 2, b);
        func_801A19F0(2, 2, &D_800EF2D0[b].pos, &D_800EF2D0[c].pos);
        func_801A1850(4, 3, c);
        func_801A19F0(7, 2, &D_800EF2D0[c].pos, &D_800EF2D0[a].pos);
        func_801A1850(9, 3, a);
        break;
    }
}

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A1EF8);

INCLUDE_ASM("asm/ovl/effect_190/nonmatchings/effect_190", func_801A2278);
