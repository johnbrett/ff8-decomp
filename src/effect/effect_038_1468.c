#include "common.h"
typedef struct {
    /** 0x00 */ s16 unk00;
    /** 0x02 */ s16 unk02;
    /** 0x04 */ u8 unk04[8];
    /** 0x0C */ s16 unk0C;
    /** 0x0E */ s16 unk0E;
} D_801B1784_Entry;
extern D_801B1784_Entry D_801B1784[10];
static s32 func_801A5C40(void);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A1468);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A1748);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A1A80);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A1E14);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A220C);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A2534);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A28D4);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A2CA8);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A3108);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A335C);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A34F0);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A3674);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A37F8);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A3940);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A3C44);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A3ECC);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A41BC);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A43F4);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A44E0);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A46FC);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A4BD0);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A4F8C);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A52F0);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A5A10);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A5AE4);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A5B34);
static s32 func_801A5C40(void) {
    s32 result = 1;
    D_801B1784_Entry *p = D_801B1784;
    s32 i;
    for (i = 0; i < 10; i++, p++) {
        if (p->unk02 != 0) {
            p->unk0C += 96;
            p->unk02 += p->unk0C;
            if (p->unk02 >= 0) {
                p->unk02 = 0;
            } else {
                result = 0;
            }
        }
    }
    return result;
}
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A5CA8);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A6538);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_1468", func_801A66DC);
