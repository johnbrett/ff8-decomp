/**
 * @file effect_038.c
 * @brief Quake
 */
#include "common.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libc.h"
#include "battle/bc_object13.h"
#include "effect/lib/entity.h"
#include "effect/lib/step.h"
#include "effect/effect_038.h"

extern BattleSpriteAnim D_801AAF24;
extern BattleSpriteAnim D_801AB068;
extern BattleSpriteAnim D_801AB1AC;
extern u8 D_801AA8F4[];
extern s16 D_801B1718;
extern s16 D_801B171A;
extern s16 D_801B171C;

void func_801A99F8(EffectEntity *arg0);
void func_801A9AB8(EffectEntity *arg0);
static void func_801A9BA4(EffectEntity *unused);
static void func_801A6EAC(EffectEntity *arg0);
static void func_801A6F10(EffectEntity *arg0);
static void func_801A758C(EffectEntity *arg0);
static void func_801A75E4(EffectEntity *arg0);
static void func_801A7794(EffectEntity *arg0);
static void func_801A781C(EffectEntity *arg0);
static void func_801A7EFC(EffectEntity *arg0);
static void func_801A9894(EffectEntity *arg0);
static s32 func_801A9BAC(EffectEntity *arg0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A67C0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A6A5C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A6CFC);

static void func_801A6EAC(EffectEntity *arg0) {
    arg0->unk056 = -128 - (rand() & 0xFF);
    arg0->unk08C = (rand() & 0x7F) - 64;
    arg0->unk08E = (rand() & 0x7F) - 64;
    arg0->pc++;
}

static void func_801A6F10(EffectEntity *arg0) {
    arg0->unk040.vz = (arg0->unk040.vz + arg0->unk08C) & 0xFFF;
    arg0->unk040.pad = (arg0->unk040.pad + arg0->unk08E) & 0xFFF;
    arg0->unk056 += 64;
    arg0->pos.vy += arg0->unk056;
    if (arg0->pos.vy >= 0) {
        D_801B1718--;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A6F90(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A6F98);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A7040);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A729C);

static void func_801A758C(EffectEntity *arg0) {
    arg0->unk04C = &D_801AB1AC;
    arg0->unk052 = 15;
    arg0->unk0A6 = -((rand() & 0xF) + 8);
    arg0->pc++;
}

static void func_801A75E4(EffectEntity *arg0) {
    if (effectStepCounter(arg0)) {
        D_801B171A--;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A763C(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A7644);

static void func_801A7794(EffectEntity *arg0) {
    arg0->unk04C = &D_801AB068;
    arg0->unk052 = 11;
    arg0->unk0A2 = -100 - (rand() & 0x7F);
    arg0->unk0A6 = (rand() & 0x7) + 6;
    arg0->unk0A0 = (rand() & 0x7F) - 64;
    arg0->unk0A4 = (rand() & 0x7F) - 64;
    arg0->pc++;
}

static void func_801A781C(EffectEntity *arg0) {
    if (effectStepCounter(arg0)) {
        D_801B171C--;
        arg0->flags |= EFFECT_FLAG_STOP;
        arg0->pc++;
    }
}

void func_801A7874(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A787C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A79D0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A7C1C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A7D94);

static void func_801A7EFC(EffectEntity *arg0) {
    arg0->unk04C = &D_801AAF24;
    arg0->unk052 = 11;
    arg0->unk0A2 = -48 - (rand() & 0xFF);
    arg0->unk0A0 = (rand() & 0x7F) - 64;
    arg0->unk0A4 = (rand() & 0x7F) - 64;
    arg0->pc++;
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A7F74);

void func_801A8030(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8038);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A80E0);

void func_801A81F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A81FC);

void func_801A82EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A82F4);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8378);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8624);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8698);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A86D0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8714);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8770);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A88E8);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8C38);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8DC0);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8E28);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A8F44);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9154);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9450);

void func_801A95D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A95DC);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9698);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A96C4);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9710);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A973C);

void func_801A9794(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A979C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A984C);

static void func_801A9894(EffectEntity *arg0) {
    if (arg0->unk024 >= 48) {
        func_800C4764(D_801AA8F4, 1, 128);
        arg0->pc++;
    }
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A98EC);

void func_801A9944(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A994C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A99F8);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9AB8);

static void func_801A9BA4(EffectEntity *unused) {
}

static s32 func_801A9BAC(EffectEntity *arg0) {
    EffectHandler handlers[3] = { func_801A99F8, func_801A9AB8, func_801A9BA4 };

    effectCacheSlotAnchors(arg0);
    effectUpdateModelBounds(arg0);
    handlers[arg0->pc](arg0);
    arg0->unk024++;
    if (arg0->flags & EFFECT_FLAG_STOP) {
        if (arg0->wait != 0) {
            return 0;
        }
        effectReleaseWait(arg0);
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9C5C);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9C70);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9CC8);

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9D18);

void func_801A9D48(void) {
}

INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038", func_801A9D50);
