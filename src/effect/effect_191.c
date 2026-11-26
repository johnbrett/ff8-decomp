/**
 * @file effect_191.c
 * @brief Doomtrain Summon (Runaway Train)
 */
#include "common.h"
#include "battle.h"
#include "effect/effect_191.h"

typedef struct {
    /** 0x00 */ u8 unk00;
    /** 0x01 */ u8 pad01[0x18 - 0x01];
} D_801A7818_Type_unk04_unk08;

typedef struct {
    /** 0x00 */ u8 pad00[0x8];
    /** 0x08 */ D_801A7818_Type_unk04_unk08 *unk08;
    /** 0x0C */ u8 pad0C[0x10 - 0x0C];
    /** 0x10 */ u8 unk10;
} D_801A7818_Type_unk04;

typedef struct {
    /** 0x00 */ u8 pad00[0x4];
    /** 0x04 */ D_801A7818_Type_unk04 *unk04;
} D_801A7818_Type;

extern D_801A7818_Type *D_801A7818;

static void func_80193AEC(void);
static void func_80193B58(void);
static void func_80193BC4(void);
static void func_80193C7C(void);
static void func_80193D14(void);
static void func_80193DCC(void);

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

static void func_80193AEC(void) {
    s32 i;

    for (i = 0; i < D_801A8DF4; i++) {
        D_800EF2D0[D_801A8DD8[i]].flags &= ~BATTLE_SLOT_FLAG_UNK04;
    }
}

static void func_80193B58(void) {
    s32 i;

    for (i = 0; i < D_801A8DF4; i++) {
        D_800EF2D0[D_801A8DD8[i]].flags |= BATTLE_SLOT_FLAG_UNK04;
    }
}

static void func_80193BC4(void) {
    s32 i;
    s32 idx;

    for (i = 0; i < D_801A8DF4; i++) {
        idx = D_801A8DD8[i];
        D_800EF2D0[idx].pos = D_801A8878[idx];
        D_800EF2D0[idx].unk094 = D_801A8C98[idx];
    }
}

static void func_80193C7C(void) {
    s32 i;
    s32 idx;

    for (i = 0; i < D_801A8DF4; i++) {
        idx = D_801A8DD8[i];
        D_801A8878[idx] = D_800EF2D0[idx].pos;
        D_800EF2D0[idx].pos.vz -= 24000;
    }
}

static void func_80193D14(void) {
    s32 i;
    s32 idx;

    for (i = 0; i < D_801A8DF4; i++) {
        idx = D_801A8DD8[i];
        D_801A8878[idx] = D_800EF2D0[idx].pos;
        D_801A8C98[idx] = D_800EF2D0[idx].unk094;
    }
}

static void func_80193DCC(void) {
    s32 i;
    s32 idx;

    for (i = 0; i < D_801A7818->unk04->unk10; i++) {
        idx = D_801A7818->unk04->unk08[i].unk00;
        D_800EF2D0[idx].unk094 = D_801A8C98[idx];
    }
}

void func_80193E90(void) {
    s32 i;
    BattleEffectSlot *slot;

    for (i = 0; i < D_801A7818->unk04->unk10; i++) {
        slot = &D_800EF2D0[D_801A7818->unk04->unk08[i].unk00];
        slot->unk094.vy = 0x100;
    }
}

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
