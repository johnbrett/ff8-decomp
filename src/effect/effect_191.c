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
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u8 pad04[0x14 - 0x04];
} D_801A8958_Type;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ u8 pad04[0x14 - 0x04];
} D_801A88B8_Type;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
} func_8019B604_arg0;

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
} func_8019B2C0_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 pad0E[0x1C - 0x0E];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_8019A620_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 pad0E[0x1C - 0x0E];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_8019876C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_80199C38_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ u8 pad10[0x1C - 0x10];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_80198004_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ u8 pad10[0x12 - 0x10];
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_8019903C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ u8 pad10[0x12 - 0x10];
    /** 0x12 */ s16 unk12;
    /** 0x14 */ u8 pad14[0x1C - 0x14];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
    /** 0x22 */ s16 unk22;
} func_8019776C_arg0;

extern D_801A88B8_Type D_801A88B8[];
extern D_801A8958_Type D_801A8958[];

s32 func_8019A620(func_8019A620_arg0 *arg0);
s32 func_8019B2C0(func_8019B2C0_arg0 *arg0);
s32 func_80198004(func_80198004_arg0 *arg0);
s32 func_8019876C(func_8019876C_arg0 *arg0);
s32 func_80199C38(func_80199C38_arg0 *arg0);
s32 func_8019903C(func_8019903C_arg0 *arg0);
s32 func_8019776C(func_8019776C_arg0 *arg0);

static void func_80197F08(void);
static void func_80197F88(void);
static void func_801986F4(void);
static void func_80198FCC(void);
static void func_80199B44(void);
static void func_80199BC0(void);
static void func_8019A5AC(void);
static void func_8019B254(void);
static s32 func_8019B604(func_8019B604_arg0 *arg0);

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

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801966C0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019672C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019679C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80196BA4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80196D30);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80196E14);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801970F8);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019714C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801971A0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801971F4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019724C);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801972A4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019776C);

static void func_80197F08(void) {
    func_8019776C_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019776C);
    task->unk0E = 34;
    task->unk12 = 15;
    task->unk1C = 0x580;
    task->unk1E = 0x380;
    task->unk20 = 50;
    task->unk0C = 0;
    task->unk22 = 120;
    for (i = 0; i < 2; i++) {
        D_801A88B8[i].unk00 = 0;
    }
}

static void func_80197F88(void) {
    func_8019776C_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019776C);
    task->unk0E = 20;
    task->unk1C = 0x680;
    task->unk1E = 0x480;
    task->unk20 = 50;
    task->unk0C = 0;
    task->unk12 = 0;
    task->unk22 = 120;
    for (i = 0; i < 2; i++) {
        D_801A88B8[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80198004);

static void func_801986F4(void) {
    func_80198004_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_80198004);
    task->unk0E = 99;
    task->unk1C = 408;
    task->unk1E = 360;
    task->unk20 = 10;
    task->unk0C = 0;
    task->unk22 = 15;
    for (i = 0; i < 2; i++) {
        D_801A88B8[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019876C);

static void func_80198FCC(void) {
    func_8019876C_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019876C);
    task->unk1C = 0x1200;
    task->unk1E = 0xB80;
    task->unk20 = 150;
    task->unk0C = 0;
    task->unk22 = 250;
    for (i = 0; i < 2; i++) {
        D_801A88B8[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019903C);

static void func_80199B44(void) {
    func_8019903C_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019903C);
    task->unk0E = 34;
    task->unk12 = 10;
    task->unk1C = 0x480;
    task->unk1E = 0x440;
    task->unk0C = 0;
    task->unk20 = 50;
    task->unk22 = 50;
    for (i = 0; i < 2; i++) {
        D_801A8958[i].unk00 = 0;
    }
}

static void func_80199BC0(void) {
    func_8019903C_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019903C);
    task->unk0E = 20;
    task->unk1C = 0x480;
    task->unk1E = 0x440;
    task->unk0C = 0;
    task->unk12 = 0;
    task->unk20 = 50;
    task->unk22 = 50;
    for (i = 0; i < 2; i++) {
        D_801A8958[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80199C38);

static void func_8019A5AC(void) {
    func_80199C38_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_80199C38);
    task->unk0E = 99;
    task->unk1C = 360;
    task->unk1E = 328;
    task->unk0C = 0;
    task->unk20 = 8;
    task->unk22 = 8;
    for (i = 0; i < 2; i++) {
        D_801A8958[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019A620);

static void func_8019B254(void) {
    func_8019A620_arg0 *task;
    s32 i;

    task = func_800B2A84(&D_801A8668, func_8019A620);
    task->unk1C = 0xC00;
    task->unk1E = 0x580;
    task->unk0C = 0;
    task->unk20 = 150;
    task->unk22 = 150;
    for (i = 0; i < 2; i++) {
        D_801A8958[i].unk00 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019B2C0);

static s32 func_8019B604(func_8019B604_arg0 *arg0) {
    func_8019B2C0_arg0 *task;
    s32 count;
    s32 i;

    if (D_800EEC5C & (BATTLE_STATE_UNK200 | BATTLE_STATE_UNK001)) {
        return 0;
    }
    if (arg0->unk0C >= 0 && arg0->unk0C < 12 && arg0->unk0C % 3 == 1) {
        count = rand() % 2 + 1;
        for (i = 0; i < count; i++) {
            task = func_800B2A84(&D_801A8668, func_8019B2C0);
            task->unk0C = 0;
            task->unk0E = i + rand() % 4;
            task->unk10 = rand() % 400 + 1000;
            task->unk12 = rand() % 2000 - 1300;
            task->unk14 = -6000 - rand() % 3000;
            task->unk16 = 12;
            task->unk1C = rand() % 3072 + 1152;
            task->unk1E = task->unk1C / 6;
            task->unk20 = task->unk22 = (rand() % 6144 + 1664) / 2;
        }
    }
    return ++arg0->unk0C > 12 ? 2 : 0;
}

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
