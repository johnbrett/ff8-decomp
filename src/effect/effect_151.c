/**
 * @file effect_151.c
 * @brief Cannon Blow
 */
#include "effect.h"
#include "psxsdk/libc.h"

#define FUNC_801A2724_UNK_LIMIT_2 2
#define FUNC_801A2724_UNK_LIMIT_4 4
#define FUNC_801A2AD0_UNK_LIMIT_2 2
#define FUNC_801A2AD0_UNK_COUNT_2 2
#define FUNC_801A2AD0_UNK_LIMIT_4 4


#define UNK_801E23B4_COUNT 100
#define UNK_801E1554_COUNT 32
#define UNK_801A3314_FLAG 0x2

typedef struct {
    /** 0x00 */ u8 unk00[12];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
    /** 0x10 */ SVECTOR unk10;
    /** 0x18 */ s16 unk18;
    /** 0x1A */ s16 pad1A;
    /** 0x1C */ s16 unk1C;
    /** 0x1E */ s16 unk1E;
} func_801A2724_arg0;

typedef struct {
    /** 0x00 */ s32 unk00;
    /** 0x04 */ s16 unk04;
    /** 0x06 */ s16 unk06;
    /** 0x08 */ SVECTOR unk08;
    /** 0x10 */ u8 pad10[8];
} D_801E23B4_entry;

extern BattleSpriteAnim D_801DD4D8;
extern BattleSpriteAnim D_801DD830;
extern BattleSpriteAnim D_801DDA50;
extern u8 *D_801E1488;
extern SVECTOR D_801E1554[][UNK_801E1554_COUNT];
extern D_801E23B4_entry D_801E1A54[UNK_801E23B4_COUNT];
extern D_801E23B4_entry D_801E23B4[UNK_801E23B4_COUNT];

static s32 func_801A2724(func_801A2724_arg0 *arg0);
static s32 func_801A2AD0(func_801A2724_arg0 *arg0);
static s32 func_801A3314(func_801A2724_arg0 *arg0);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A0630);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A0C30);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A1178);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A17E0);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A1A78);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A1B98);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A1D3C);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A21D0);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A2330);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A2448);

static s32 func_801A2724(func_801A2724_arg0 *arg0) {
    BattleSpritePrim *prim;
    D_801E23B4_entry *particle;
    s32 i;
    s32 j;
    s32 active;
    s16 nextOffset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801DD830;
    prim->flags = BATTLE_SPRITE_FLAG_UV_INSET;
    active = 0;
    for (i = 0; i < UNK_801E23B4_COUNT; i++) {
        if (D_801E23B4[i].unk00 & arg0->unk18) {
            prim->frame = D_801E23B4[i].unk04;
            func_800C96E4(&D_801E23B4[i].unk08, D_801E23B4[i].unk06, -(D_801E23B4[i].unk06 >> 4));
            D_801E1488 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E1488);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E23B4[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801E23B4[i].unk00 = 0;
                } else {
                    D_801E23B4[i].unk06 += D_801E23B4[i].unk06 >> 5;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        if (arg0->unk1E > FUNC_801A2724_UNK_LIMIT_2) {
            arg0->unk1E--;
        }
        if (arg0->unk1C < UNK_801E1554_COUNT) {
            for (i = arg0->unk1C; i >= arg0->unk1C - arg0->unk1E; i--) {
                for (j = 0; j < UNK_801E23B4_COUNT; j++) {
                    if (!D_801E23B4[j].unk00) {
                        break;
                    }
                }
                if (j >= UNK_801E23B4_COUNT) {
                    break;
                }
                particle = &D_801E23B4[j];
                particle->unk00 = arg0->unk18;
                particle->unk04 = 0;
                particle->unk06 = rand() % 1792 + 2816;
                particle->unk08 = D_801E1554[arg0->unk0E][i];
                particle->unk08.vx += rand() % 200 - 100;
                particle->unk08.vy += rand() % 200 - 100;
                particle->unk08.vz += rand() % 200 - 100;
            }
        }
        if (++arg0->unk0C >= FUNC_801A2724_UNK_LIMIT_4 && !active) {
            return 2;
        }
    }
    return 0;
}

static s32 func_801A2AD0(func_801A2724_arg0 *arg0) {
    BattleSpritePrim *prim;
    D_801E23B4_entry *particle;
    s32 i;
    s32 j;
    s32 k;
    s32 active;
    s16 nextOffset;

    prim = func_800B3698(sizeof(BattleSpritePrim));
    prim->anim = &D_801DDA50;
    prim->flags = 0;
    active = 0;
    for (i = 0; i < UNK_801E23B4_COUNT; i++) {
        if (D_801E1A54[i].unk00 & arg0->unk18) {
            prim->frame = D_801E1A54[i].unk04;
            func_800C96E4(&D_801E1A54[i].unk08, D_801E1A54[i].unk06, -(D_801E1A54[i].unk06 >> 3));
            D_801E1488 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E1488);
            if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
                D_801E1A54[i].unk04++;
                nextOffset = prim->nextOffset;
                if (nextOffset < 0) {
                    D_801E1A54[i].unk00 = 0;
                } else {
                    D_801E1A54[i].unk06 += D_801E1A54[i].unk06 >> 5;
                    active++;
                }
            }
        }
    }
    func_800B36B8(sizeof(BattleSpritePrim));

    if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
        arg0->unk1C += arg0->unk1E;
        if (arg0->unk1E > FUNC_801A2AD0_UNK_LIMIT_2) {
            arg0->unk1E--;
        }
        if (arg0->unk1C < UNK_801E1554_COUNT) {
            for (i = arg0->unk1C; i >= arg0->unk1C - arg0->unk1E; i--) {
                for (k = 0; k < FUNC_801A2AD0_UNK_COUNT_2; k++) {
                    for (j = 0; j < UNK_801E23B4_COUNT; j++) {
                        if (!D_801E1A54[j].unk00) {
                            break;
                        }
                    }
                    if (j >= UNK_801E23B4_COUNT) {
                        break;
                    }
                    particle = &D_801E1A54[j];
                    particle->unk00 = arg0->unk18;
                    particle->unk04 = 0;
                    particle->unk06 = rand() % 2048 + 1024;
                    particle->unk08 = D_801E1554[arg0->unk0E][i];
                    particle->unk08.vx += rand() % 300 - 150;
                    particle->unk08.vy += rand() % 300 - 150;
                    particle->unk08.vz += rand() % 300 - 150;
                }
            }
        }
        if (++arg0->unk0C >= FUNC_801A2AD0_UNK_LIMIT_4 && !active) {
            return 2;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A2E70);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A3164);

static s32 func_801A3314(func_801A2724_arg0 *arg0) {
    BattleSpritePrim *prim;

    if (arg0->unk0E > 0) {
        if (D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200)) {
            return 0;
        }
        arg0->unk0E--;
    } else {
        func_800C96E4(&arg0->unk10, arg0->unk1C, -(arg0->unk1C >> 4));
        prim = func_800B3698(sizeof(BattleSpritePrim));
        prim->anim = &D_801DD4D8;
        prim->frame = arg0->unk0C;
        prim->flags = 0;
        D_801E1488 = func_800C9E10(prim, D_800FA5E8->ot, 2, D_801E1488);
        func_800B36B8(sizeof(BattleSpritePrim));
        if (!(D_800EEC5C & (BATTLE_STATE_UNK001 | BATTLE_STATE_UNK200))) {
            arg0->unk0C++;
            return (prim->nextOffset >> 14) & UNK_801A3314_FLAG;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A3424);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A40B4);

INCLUDE_ASM("asm/ovl/effect_151/nonmatchings/effect_151", func_801A410C);
