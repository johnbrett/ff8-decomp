/**
 * @file effect_191.c
 * @brief Doomtrain Summon (Runaway Train)
 */
#include "common.h"
#include "psxsdk/libgte.h"
#include "battle/bc_object9.h"
#include "effect/effect_191.h"

typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ s16 unk02;
    /** 0x04 */ s16 unk04;
} func_8019177C_arg1;

typedef struct {
    /** 0x00 */ u8 pad00[0xC];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ u8 pad10[0x14 - 0x10];
    /** 0x14 */ s16 *unk14;
    /** 0x18 */ void *unk18;
    /** 0x1C */ void *unk1C;
} func_801927A4_task;

typedef struct {
    /** 0x00 */ u8 *unk00;
    /** 0x04 */ s32 unk04;
} func_80192BC8_arg0;

s32 func_801918C4(func_801927A4_task *arg0);

static s32 func_80191748(s16 **arg0);
static void func_8019177C(s16 **arg0, func_8019177C_arg1 *arg1);
static s32 func_801917CC(s32 arg0, s32 arg1);
static void func_801927A4(s16 *arg0, void *arg1, void *arg2);
static s32 func_80192BC8(func_80192BC8_arg0 *arg0, s16 arg1);
static s16 func_80192C3C(func_80192BC8_arg0 *arg0);
static s16 func_80192CB8(func_80192BC8_arg0 *arg0);
static s16 func_80192D78(func_80192BC8_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190000);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190320);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801906B4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190AA4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80190FB4);

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801915C4);

static s32 func_80191748(s16 **arg0) {
    s32 value;

    value = *(*arg0)++;
    if (value < 0) {
        value = D_801A8DF6[-value];
    }
    return value;
}

static void func_8019177C(s16 **arg0, func_8019177C_arg1 *arg1) {
    arg1->unk00 = *(*arg0)++ * D_801A8EFC;
    arg1->unk02 = *(*arg0)++;
    arg1->unk04 = *(*arg0)++;
}

static s32 func_801917CC(s32 arg0, s32 arg1) {
    s32 start;
    s32 count;
    s32 i;

    start = arg0;
    if (arg1 > 0) {
        count = arg1 >> 8;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        count = (arg1 & 0xFF) + 1;
    } else if (arg1 < 0) {
        arg1 = -arg1;
        count = arg1 >> 8;
        arg0 = 0x1000 - arg0;
        for (i = 0; i < count; i++) {
            arg0 = rsin(arg0 / 4);
        }
        arg0 = 0x1000 - arg0;
        count = (arg1 & 0xFF) + 1;
    } else {
        return arg0;
    }
    arg0 = (arg0 * count + start * (0x100 - count)) >> 8;
    return arg0;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801918C4);

static void func_801927A4(s16 *arg0, void *arg1, void *arg2) {
    func_801927A4_task *task;

    task = func_800B2A84(&D_801A8668, func_801918C4);
    task->unk0C = 0;
    task->unk0E = 0;
    task->unk14 = arg0;
    task->unk18 = arg1;
    task->unk1C = arg2;
    D_801A8EFC = 1;
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80192814);

static s32 func_80192BC8(func_80192BC8_arg0 *arg0, s16 arg1) {
    s32 pos;
    u8 *data;
    s32 value;
    s32 shift;
    s16 result;

    pos = arg0->unk04;
    data = arg0->unk00;
    value = (data[0] | (data[1] << 8) | (data[2] << 16)) >> pos;
    arg0->unk00 = data + ((pos + arg1) >> 3);
    arg0->unk04 = (pos + arg1) & 7;
    value &= ~(~0U << arg1);
    shift = 16 - arg1;
    result = value << shift;
    return result >> shift;
}

static s16 func_80192C3C(func_80192BC8_arg0 *arg0) {
    u8 *data;
    s32 pos;
    s32 index;

    data = arg0->unk00;
    pos = arg0->unk04;
    index = ((data[0] | (data[1] << 8)) >> pos) & 3;
    if (pos < 6) {
        arg0->unk04 = pos + 2;
    } else {
        arg0->unk00 = data + 1;
        arg0->unk04 = (arg0->unk04 + 2) & 7;
    }
    return func_80192BC8(arg0, D_801A77D0[index]);
}

static s16 func_80192CB8(func_80192BC8_arg0 *arg0) {
    u8 *data;
    s32 pos;
    s32 value;

    data = arg0->unk00;
    pos = arg0->unk04;
    value = *data & (1 << pos);
    if (pos < 7) {
        arg0->unk04 = pos + 1;
    } else {
        arg0->unk00 = data + 1;
        arg0->unk04 = 0;
    }
    if (value == 0) {
        return 0;
    }
    data = arg0->unk00;
    pos = arg0->unk04;
    value = ((data[0] | (data[1] << 8)) >> pos) & 3;
    if (pos < 6) {
        arg0->unk04 = pos + 2;
    } else {
        arg0->unk00 = data + 1;
        arg0->unk04 = (arg0->unk04 + 2) & 7;
    }
    return func_80192BC8(arg0, D_801A77D4[value]);
}

static s16 func_80192D78(func_80192BC8_arg0 *arg0) {
    u8 *data;
    s32 pos;
    s32 bit;

    data = arg0->unk00;
    pos = arg0->unk04;
    bit = *data & (1 << pos);
    if (pos < 7) {
        arg0->unk04 = pos + 1;
    } else {
        arg0->unk00 = data + 1;
        arg0->unk04 = 0;
    }
    if (bit == 0) {
        return 0x400;
    }
    return func_80192BC8(arg0, 16) + 0x400;
}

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
