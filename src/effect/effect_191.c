/**
 * @file effect_191.c
 * @brief Doomtrain Summon (Runaway Train)
 */
#include "common.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "battle/bc_object14.h"
#include "effect/effect_191.h"

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
} func_801937F8_task;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ u8 pad10[0x18 - 0x10];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
} func_801938AC_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
} func_8019E1E8_arg0;

typedef union {
    u8 b;
    s16 h;
} func_8019D48C_unk;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ func_8019D48C_unk unk0E;
} func_8019D48C_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x1E - 0x16];
    /** 0x1E */ s16 unk1E;
} func_80195868_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ u8 pad16[0x18 - 0x16];
    /** 0x18 */ s16 unk18;
    /** 0x1A */ u8 pad1A[0x1C - 0x1A];
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
    /** 0x20 */ s16 unk20;
} func_80195304_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ s16 unk10;
    /** 0x12 */ s16 unk12;
    /** 0x14 */ s16 unk14;
    /** 0x16 */ s16 unk16;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 unk1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ u8 pad1E[0x20 - 0x1E];
    /** 0x20 */ s16 unk20;
} func_8019481C_arg0;

void func_80193848(void);
void func_80193878(void);
s32 func_8019481C(func_8019481C_arg0 *arg0);
s32 func_80195304(func_80195304_arg0 *arg0);
s32 func_80195868(func_80195868_arg0 *arg0);

static void func_801937F8(void *arg0);
static s32 func_801938AC(func_801938AC_arg0 *arg0);
static s32 func_80193978(func_801938AC_arg0 *arg0);
static void func_80193A64(void);
static void func_80193AA8(void);
static void func_80194B54(void);
static void func_80195808(void);
static void func_80195C18(void);
static s32 func_8019D48C(func_8019D48C_arg0 *arg0);
static s32 func_8019E1E8(func_8019E1E8_arg0 *arg0);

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

static void func_801937F8(void *arg0) {
    func_801937F8_task *task;

    task = func_800B2A84(&D_801A8668, arg0);
    task->unk0C = 0;
    task->unk0E = 0;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193824);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193848);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193878);

static s32 func_801938AC(func_801938AC_arg0 *arg0) {
    func_800C6DB4(arg0->unk18 / arg0->unk0E * arg0->unk0C, 0);
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unk0C < arg0->unk0E) {
        return 0;
    }
    if (arg0->unk1A != 0) {
        func_80193878();
    }
    return 2;
}

static s32 func_80193978(func_801938AC_arg0 *arg0) {
    func_800C6DB4(arg0->unk18 - arg0->unk18 / arg0->unk0E * arg0->unk0C, 0);
    if (arg0->unk0C == 0 && arg0->unk1A != 0) {
        func_80193848();
    }
    if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
        return 0;
    }
    if (++arg0->unk0C < arg0->unk0E) {
        return 0;
    }
    func_800C6DB4(0, 0);
    return 2;
}

static void func_80193A64(void) {
    func_801938AC_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_801938AC);
    task->unk0E = 16;
    task->unk18 = ONE;
    task->unk0C = 0;
    task->unk1A = 1;
}

static void func_80193AA8(void) {
    func_801938AC_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80193978);
    task->unk0E = 16;
    task->unk18 = ONE;
    task->unk0C = 0;
    task->unk1A = 1;
}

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

static void func_80194B54(void) {
    func_8019481C_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_8019481C);
    task->unk0C = 0;
    task->unk0E = 0;
    task->unk10 = 3200;
    task->unk12 = 0;
    task->unk14 = -3200;
    task->unk16 = 103;
    task->unk18 = -0x400;
    task->unk1A = 1;
    task->unk1C = ONE;
    task->unk20 = 1;
    task = func_800B2A84(&D_801A8668, func_8019481C);
    task->unk0C = 0;
    task->unk0E = 1;
    task->unk10 = -3200;
    task->unk12 = 0;
    task->unk14 = 3200;
    task->unk16 = 103;
    task->unk18 = 0x400;
    task->unk1A = 1;
    task->unk1C = ONE;
    task->unk20 = 0;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194C30);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80194FA0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195304);

static void func_80195808(void) {
    func_80195304_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80195304);
    task->unk0C = 0;
    task->unk0E = 1;
    task->unk10 = 0;
    task->unk12 = 0;
    task->unk14 = -2000;
    task->unk18 = 0;
    task->unk1C = 2000;
    task->unk1E = 0x1000;
    task->unk20 = -90;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80195868);

static void func_80195C18(void) {
    func_80195868_arg0 *task;

    task = func_800B2A84(&D_801A8668, func_80195868);
    task->unk0C = 0;
    task->unk0E = 2;
    task->unk10 = 0;
    task->unk12 = -200;
    task->unk14 = -30000;
    task->unk1E = 0x800;
}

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

static s32 func_8019D48C(func_8019D48C_arg0 *arg0) {
    if (arg0->unk0C == 1) {
        func_800B2FF8(D_801A8678 + 0x10000, &arg0->unk0E.b);
    }
    arg0->unk0C++;
    return arg0->unk0E.h != 0 ? 2 : 0;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019D4EC);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_8019DC00);

static s32 func_8019E1E8(func_8019E1E8_arg0 *arg0) {
    s32 done;

    done = (func_800B2B68(&D_801A8668) == 0) * 2;
    arg0->unk0C++;
    return done;
}
