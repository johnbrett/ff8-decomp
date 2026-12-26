#include "common.h"
#include "psxsdk/libgte.h"
#include "world.h"
#include "world/we_object10.h"
#include "world/we_object11.h"

#define UNK_60_08 0x08
#define UNK_60_10 0x10

extern LookupTarget *D_800DD8F8[32];
extern LookupTarget *D_800E1D58[];
extern MATRIX D_800C5DB8;
extern MATRIX D_800C5DD8;

void func_800C3278(s32 *arg0, MATRIX *arg1);
extern LookupTarget *func_800C02D8(void *arg0, s32 arg1, s32 arg2, s32 arg3);
static LookupTarget *func_800C0CA4(s32 arg0, void *arg1, LookupTarget *arg2);
static LookupTarget *func_800C1718(s32 arg0, s32 arg1, LookupTarget *arg2);

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BF80C);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFBFC);
void func_800BFCC0(s32 *arg0, MATRIX *arg1) {
    s32 i;

    for (i = 0; i < 32; i++) {
        D_800DD8F8[i] = D_800DDB00[i];
    }
    func_800C3278(&arg0[BSC_COLORTAG_IDX], arg1);
}
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800BFD10);

void func_800BFFEC(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        D_800E1D58[i] = NULL;
    }
    for (i = 0; i < 32; i++) {
        D_800DDB00[i] = NULL;
    }
    SetFarColor(0, 60, 120);
    SetFogFar(2048, 512);
    SetFogNear(512, 512);
    SetColorMatrix(&D_800C5DB8);
    SetLightMatrix(&D_800C5DD8);
}

void func_800C0084(s32 arg0, SVECTOR *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        D_800DDB00[arg0]->unk10 = *arg1;
        D_800DDB00[arg0]->unk60 &= ~(UNK_60_08 | UNK_60_10);
        break;
    case 1:
        D_800DDB00[arg0]->unk10.vx += arg1->vx;
        D_800DDB00[arg0]->unk10.vy += arg1->vy;
        D_800DDB00[arg0]->unk10.vz += arg1->vz;
        D_800DDB00[arg0]->unk60 &= ~(UNK_60_08 | UNK_60_10);
        break;
    }
}

void func_800C0154(s32 arg0, SVECTOR *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        D_800DDB00[arg0]->unk18 = *arg1;
        D_800DDB00[arg0]->unk60 &= ~(UNK_60_08 | UNK_60_10);
        break;
    case 1:
        D_800DDB00[arg0]->unk18.vx += arg1->vx;
        D_800DDB00[arg0]->unk18.vy += arg1->vy;
        D_800DDB00[arg0]->unk18.vz += arg1->vz;
        D_800DDB00[arg0]->unk60 &= ~(UNK_60_08 | UNK_60_10);
        break;
    }
}

void func_800C0224(s32 arg0, VECTOR *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        D_800DDB00[arg0]->unk20 = *arg1;
        break;
    case 1:
        D_800DDB00[arg0]->unk20.vx += arg1->vx;
        D_800DDB00[arg0]->unk20.vy += arg1->vy;
        D_800DDB00[arg0]->unk20.vz += arg1->vz;
        break;
    }
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C02D8);

static LookupTarget *func_800C0CA4(s32 arg0, void *arg1, LookupTarget *arg2) {
    if (D_800E1D58[arg0] != NULL) {
        return NULL;
    }
    D_800E1D58[arg0] = arg2;
    arg2->unk44 = NULL;
    return func_800C02D8(arg1, 17, arg0, arg0);
}
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C0D00);

static LookupTarget *func_800C1718(s32 arg0, s32 arg1, LookupTarget *arg2) {
    if (D_800DDB00[arg0] != NULL) {
        return NULL;
    }
    D_800DDB00[arg0] = arg2;
    arg2->unk0 = arg1;
    D_800DDB00[arg0]->unk60 = 0;
    D_800DDB00[arg0]->unk10.vx = 0;
    D_800DDB00[arg0]->unk10.vy = 400;
    D_800DDB00[arg0]->unk10.vz = 0;
    D_800DDB00[arg0]->unk18.vx = 0;
    D_800DDB00[arg0]->unk18.vy = 0;
    D_800DDB00[arg0]->unk18.vz = 0;
    D_800DDB00[arg0]->unk20.vx = 4096;
    D_800DDB00[arg0]->unk20.vy = 4096;
    D_800DDB00[arg0]->unk20.vz = 4096;
    D_800DDB00[arg0]->unk50 = 0;
    D_800DDB00[arg0]->field52 = 0;
    D_800DDB00[arg0]->unk60 = 0;
    return arg2 + 1;
}

INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C17E4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C22B0);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C239C);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2B04);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C2C00);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3278);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3674);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3714);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3918);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3B74);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3CE4);
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3DB0);
