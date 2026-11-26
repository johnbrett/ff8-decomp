/**
 * @file effect_191.c
 * @brief Doomtrain Summon (Runaway Train)
 */
#include "common.h"
#include "battle/bc_object11.h"
#include "psxsdk/libgte.h"
#include "effect/effect_191.h"

typedef union {
    s32 w;
    s16 h;
} func_80193824_unk;

typedef struct {
    /** 0x00 */ func_80193824_unk unk00;
    /** 0x04 */ s32 unk04;
    /** 0x08 */ func_80193824_unk unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s16 unk10;
} func_80193824_arg0;

typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ s16 unk02;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ u8 pad06[0x0C - 0x06];
    /** 0x0C */ MATRIX unk0C;
    /** 0x2C */ u8 pad2C[0x30 - 0x2C];
} func_8019331C_unk2;

typedef struct {
    /** 0x00 */ u8 unk00;
    /** 0x01 */ u8 pad01[0x8 - 0x1];
    /** 0x08 */ s16 unk08;
    /** 0x0A */ s16 unk0A;
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ u8 pad0E[0x14 - 0x0E];
    /** 0x14 */ func_8019331C_unk2 unk14[1];
} func_8019331C_unk1;

typedef struct {
    /** 0x00 */ func_8019331C_unk1 *unk00;
    /** 0x04 */ u8 pad04[0x8 - 0x4];
    /** 0x08 */ s32 *unk08;
} func_8019331C_unk0;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ func_8019331C_unk0 *unk04;
    /** 0x08 */ s32 unk08;
} func_8019331C_arg0;

#define FUNC_8019331C_ARG1_UNK100 0x100
#define FUNC_8019331C_ARG1_UNK400 0x400
#define FUNC_8019331C_ARG1_UNK800 0x800

typedef union {
    u16 h;
    u8 b;
} func_8019331C_unk;

typedef struct {
    /** 0x00 */ func_8019331C_unk unk00;
    /** 0x02 */ s16 unk02;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ u8 unk06;
    /** 0x07 */ u8 unk07;
} func_8019331C_arg1;

typedef struct {
    /** 0x00 */ u8 pad00[0x60];
    /** 0x60 */ func_8019331C_arg0 unk60;
    /** 0x6C */ func_8019331C_arg1 unk6C;
} func_80193564_arg0;

#define FUNC_80193594_ARG0_UNK01 0x1

typedef struct {
    /** 0x00 */ u16 unk00;
    /** 0x02 */ u8 pad02[0x60 - 0x02];
    /** 0x60 */ func_8019331C_arg0 unk60;
    /** 0x6C */ func_8019331C_arg1 unk6C;
} func_80193594_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x2];
    /** 0x02 */ u16 unk02;
    /** 0x04 */ u8 pad04[0x30 - 0x4];
    /** 0x30 */ u8 *unk30;
} func_801936F0_unk;

typedef struct {
    /** 0x00 */ u8 pad00[0x84];
    /** 0x84 */ func_801936F0_unk *unk84;
} func_801936F0_arg0;

typedef struct {
    /** 0x00 */ void *unk00;
    /** 0x04 */ void *unk04;
    /** 0x08 */ void *unk08;
} func_801934E0_unk;

typedef struct {
    /** 0x00 */ u8 pad00[0x2];
    /** 0x02 */ s16 unk02;
    /** 0x04 */ u8 pad04[0xC - 0x4];
    /** 0x0C */ func_801934E0_unk unk0C;
    /** 0x18 */ u8 pad18[0x30 - 0x18];
    /** 0x30 */ void *unk30;
} func_801934E0_arg1;

typedef struct {
    /** 0x00 */ u16 unk00;
    /** 0x02 */ u8 pad02[0x7 - 0x2];
    /** 0x07 */ u8 unk07;
    /** 0x08 */ u8 pad08[0x28 - 0x8];
    /** 0x28 */ s32 unk28;
    /** 0x2C */ u8 pad2C[0x60 - 0x2C];
    /** 0x60 */ u8 unk60;
    /** 0x61 */ u8 unk61;
    /** 0x62 */ u8 pad62[0x64 - 0x62];
    /** 0x64 */ func_801934E0_unk *unk64;
    /** 0x68 */ func_801934E0_unk *unk68;
    /** 0x6C */ u8 pad6C[0x78 - 0x6C];
    /** 0x78 */ s32 unk78;
    /** 0x7C */ s32 unk7C;
    /** 0x80 */ u8 pad80[0x84 - 0x80];
    /** 0x84 */ func_801934E0_arg1 *unk84;
} func_801934E0_arg0;

typedef struct {
    /** 0x00 */ u8 pad00[0x4];
    /** 0x04 */ s32 unk04;
    /** 0x08 */ s32 unk08;
    /** 0x0C */ s32 unk0C;
    /** 0x10 */ s32 unk10;
} func_801934E0_arg2;

s32 func_80192DEC(func_8019331C_arg0 *arg0, func_8019331C_arg1 *arg1);

static void func_8019331C(func_8019331C_arg0 *arg0, func_8019331C_arg1 *arg1, s16 arg2);
static s32 func_801933F0(func_8019331C_arg0 *arg0, MATRIX *arg1, MATRIX *arg2);
static void func_801934E0(func_801934E0_arg0 *arg0, func_801934E0_arg1 *arg1, func_801934E0_arg2 *arg2, s16 arg3);
static void func_80193564(func_80193564_arg0 *arg0, s16 arg1);
static void func_80193594(func_80193594_arg0 *arg0);
static void func_801936F0(func_801936F0_arg0 *arg0, s32 arg1, s32 arg2);
static void func_80193824(func_80193824_arg0 *arg0);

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

static void func_8019331C(func_8019331C_arg0 *arg0, func_8019331C_arg1 *arg1, s16 arg2) {
    s32 *table;
    func_8019331C_unk1 *unk;
    s32 i;
    s32 offset;
    func_8019331C_unk2 *elem;

    table = arg0->unk04->unk08;
    offset = table[arg2 + 1];
    arg1->unk00.b = arg2;
    arg1->unk06 = 0;
    arg1->unk07 = *((u8 *)table + offset);
    arg1->unk02 = 1;
    arg1->unk04 = 0;
    arg1->unk00.h &= ~(FUNC_8019331C_ARG1_UNK400 | FUNC_8019331C_ARG1_UNK800);
    if (arg1->unk00.h & FUNC_8019331C_ARG1_UNK100) {
        arg1->unk07 = (arg1->unk07 - 1) * 2 + 1;
    }
    unk = arg0->unk04->unk00;
    unk->unk08 = 0;
    unk->unk0A = 0;
    unk->unk0C = 0;
    for (i = 0; i < unk->unk00; i++) {
        elem = unk->unk14;
        elem[i].unk04 = 0;
        elem[i].unk02 = 0;
        elem[i].unk00 = 0;
    }
    func_80192DEC(arg0, arg1);
}

static s32 func_801933F0(func_8019331C_arg0 *arg0, MATRIX *arg1, MATRIX *arg2) {
    func_8019331C_unk1 *unk;
    func_8019331C_unk2 *elem;
    s32 i;
    s32 result;

    unk = arg0->unk04->unk00;
    result = 0;
    elem = unk->unk14;
    for (i = 0; i < unk->unk00; i++) {
        CompMatrix(arg2, &elem->unk0C, &elem->unk0C);
        if (elem->unk0C.t[2] < -32000) {
            elem->unk0C.t[2] = -32000;
            result |= D_801A77D8[i];
        } else if (elem->unk0C.t[2] > 32000) {
            elem->unk0C.t[2] = 32000;
            result |= D_801A77D8[i];
        }
        CompMatrix(arg1, &elem->unk0C, &elem->unk0C);
        elem++;
    }
    return result;
}

static void func_801934E0(func_801934E0_arg0 *arg0, func_801934E0_arg1 *arg1, func_801934E0_arg2 *arg2, s16 arg3) {
    func_801934E0_unk *unk;

    arg0->unk00 = 2;
    arg0->unk28 = 0x808080;
    unk = &arg1->unk0C;
    arg0->unk07 = 0;
    arg0->unk61 = 0;
    arg0->unk60 = 0;
    arg0->unk68 = unk;
    arg0->unk64 = unk;
    arg0->unk78 = 0;
    arg0->unk7C = -1;
    arg0->unk84 = arg1;
    unk->unk00 = (u8 *)arg2 + arg2->unk04;
    unk->unk04 = (u8 *)arg2 + arg2->unk08;
    unk->unk08 = (u8 *)arg2 + arg2->unk0C;
    arg1->unk02 = arg3;
    arg1->unk30 = (u8 *)arg2 + arg2->unk10;
}

static void func_80193564(func_80193564_arg0 *arg0, s16 arg1) {
    func_8019331C(&arg0->unk60, &arg0->unk6C, arg1);
}

static void func_80193594(func_80193594_arg0 *arg0) {
    if (func_80192DEC(&arg0->unk60, &arg0->unk6C) == 1 && !(arg0->unk00 & FUNC_80193594_ARG0_UNK01)) {
        func_8019331C(&arg0->unk60, &arg0->unk6C, arg0->unk6C.unk00.b);
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_80193608);

static void func_801936F0(func_801936F0_arg0 *arg0, s32 arg1, s32 arg2) {
    func_801936F0_unk *unk;
    u8 *data;
    u8 *p;
    u8 *q;
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    RECT rect;

    unk = arg0->unk84;
    data = unk->unk30;
    if (data != NULL && data[arg1] != 0) {
        p = data + data[arg1];
        q = &p[arg2 * 2 + 5];
        n = p[0];
        for (i = 0; i < 12; i++) {
            if ((unk->unk02 >> i) & 1) {
                if (--n == -1) {
                    n = i;
                    break;
                }
            }
        }
        x = 0x340 - n / 2 * 64;
        y = (n & 1) << 7;
        rect.x = q[0] + x;
        rect.y = q[1] + y + 0x100;
        rect.w = p[3];
        rect.h = p[4];
        func_800BB140(&rect, p[1] + x, p[2] + y + 0x100);
    }
}

INCLUDE_ASM("asm/ovl/effect_191/nonmatchings/effect_191", func_801937F8);

static void func_80193824(func_80193824_arg0 *arg0) {
    arg0->unk00.w = arg0->unk04 = arg0->unk08.w = arg0->unk0C = 0;
    arg0->unk00.h = arg0->unk08.h = arg0->unk10 = ONE;
}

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
