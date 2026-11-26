/**
 * @file effect_191.c
 * @brief Doomtrain Summon (Runaway Train)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "psxsdk/libc.h"
#include "effect/effect_191.h"

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x1C - 0x16];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_80196E14_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_801962EC_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 pad0E[0x10 - 0x0E];
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ u8 pad18[0x1C - 0x18];
    /** 0x1C */ s16 unk1C;
} func_80196BA4_arg0;

s32 func_801962EC(func_801962EC_arg0 *arg0);
s32 func_80196BA4(func_80196BA4_arg0 *arg0);
s32 func_80196E14(func_80196E14_arg0 *arg0);

static void func_801966C0(void);
static void func_8019672C(void);
static void func_80196D30(void);
static void func_801970F8(void);
static void func_8019714C(void);
static void func_801971A0(void);
static void func_801971F4(void);
static void func_8019724C(void);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190000);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190320);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801906B4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190AA4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190FB4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801915C4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80191748);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019177C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801917CC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801918C4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801927A4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80192814);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80192BC8);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80192C3C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80192CB8);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80192D78);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80192DEC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019331C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801933F0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801934E0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193564);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193594);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193608);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801936F0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801937F8);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193824);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193848);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193878);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801938AC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193978);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193A64);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193AA8);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193AEC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193B58);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193BC4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193C7C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193D14);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193DCC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193E90);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193F24);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194080);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801941D4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194324);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194518);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801946C0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019481C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194B54);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194C30);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194FA0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195304);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195808);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195868);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195C18);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195C68);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801962EC);

static void func_801966C0(void) {
    func_801962EC_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_801962EC);
    task->unk0E = 19;
    task->unk12 = -200;
    task->unk14 = 30000;
    task->unk16 = 30;
    task->unk1C = 900;
    task->unk20 = 0x800;
    task->unk0C = 0;
    task->unk10 = 0;
    task->unk1E = 0;
    task->unk22 = -2000;
}

static void func_8019672C(void) {
    func_801962EC_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_801962EC);
    task->unk0E = 42;
    task->unk12 = -400;
    task->unk14 = 30000;
    task->unk16 = 20;
    task->unk1C = 2000;
    task->unk1E = 800;
    task->unk20 = 0x1400;
    task->unk0C = 0;
    task->unk10 = 0;
    task->unk22 = -3000;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019679C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80196BA4);

static void func_80196D30(void) {
    func_80196BA4_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80196BA4);
    task->unk10.vy = -1150;
    task->unk0C = 0;
    task->unk10.vx = 0;
    task->unk10.vz = -9750;
    ApplyMatrixSV(&D_801A86C8, &task->unk10, &task->unk10);
    task->unk10.vx += D_801A86C8.t[0];
    task->unk10.vy += D_801A86C8.t[1];
    task->unk10.vz += D_801A86C8.t[2];
    task->unk1C = 0xB00;
    D_801A8C18 = rand() % 4096;
    D_801A8C1C = 0x110;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80196E14);

static void func_801970F8(void) {
    func_80196E14_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unk0C = 0;
    task->unk0E = 33;
    task->unk10 = 0;
    task->unk12 = -1150;
    task->unk14 = -9700;
    task->unk1C = 0xF00;
    task->unk1E = 0xF00;
}

static void func_8019714C(void) {
    func_80196E14_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unk0C = 0;
    task->unk0E = 99;
    task->unk10 = 0;
    task->unk12 = -1150;
    task->unk14 = -9700;
    task->unk1C = 0x1C00;
    task->unk1E = 0x1C00;
}

static void func_801971A0(void) {
    func_80196E14_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unk0C = 0;
    task->unk0E = 18;
    task->unk10 = 0;
    task->unk12 = -1150;
    task->unk14 = -9700;
    task->unk1C = 0xF00;
    task->unk1E = 0xF00;
}

static void func_801971F4(void) {
    func_80196E14_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unk0C = 0;
    task->unk0E = 52;
    task->unk10 = 0;
    task->unk12 = -1170;
    task->unk14 = -9700;
    task->unk1C = 0x1300;
    task->unk1E = 0x1000;
}

static void func_8019724C(void) {
    func_80196E14_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80196E14);
    task->unk0C = 0;
    task->unk0E = 10;
    task->unk10 = 0;
    task->unk12 = -1170;
    task->unk14 = -9700;
    task->unk1C = 0x1300;
    task->unk1E = 0x1000;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801972A4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019776C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80197F08);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80197F88);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80198004);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801986F4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019876C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80198FCC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019903C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80199B44);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80199BC0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80199C38);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019A5AC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019A620);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019B254);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019B2C0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019B604);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019B8AC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019BE70);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019C514);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019CB5C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019CD28);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019D0B4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019D48C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019D4EC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019DC00);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019E1E8);
