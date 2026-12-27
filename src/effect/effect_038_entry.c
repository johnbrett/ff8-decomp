#include "common.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/lib/entity.h"
#include "effect/effect_038.h"
#include "effect/effect_038_entry.h"
typedef struct {
    /** 0x00000 */ u8 unk00000[81920];
    /** 0x14000 */ u8 unk14000[1];
} D_801AB3BC_Data;
typedef struct {
    /** 0x000 */ u8 unk000[3264];
    /** 0xCC0 */ u8 unkCC0[1];
} D_801B1780_Data;
typedef struct {
    /** 0x0000 */ u8 unk0000[46592];
    /** 0xB600 */ D_801B1780_Data unkB600;
} D_801B177C_Data;
extern u8 D_801AAA7C[];
extern u8 D_801B1940[];
extern void *D_801AB3B4;
extern D_801AB3BC_Data *D_801AB3BC;
extern D_801AB3BC_Data *D_801AB3C0;
extern u8 *D_801AB3C4;
extern D_801B177C_Data *D_801B177C;
extern D_801B1780_Data *D_801B1780;
extern u8 D_801AB3D4[];
extern u8 D_801AB4A4[];
extern u8 D_801AB4B4[];
extern u8 D_801AB614[];
extern u8 D_801AB624[];
extern u8 D_801AB834[];
extern u8 D_801AB844[];
extern u8 D_801AFB74[];
extern u8 D_801AFB84[];
extern u8 D_801B1704[];
void *func_801A0000(EffectAnimSet *arg0) {
    EffectEntity *entity;
    u8 slot;
    slot = arg0->anims->parts->unk000;
    func_800B2A00(D_801AB4A4, D_801AB3D4, 100, 2);
    entity = effectSpawnTask(D_801AB4A4, func_801A9D50, 100, NULL);
    entity->animSet = arg0;
    entity->unk02D = slot;
    entity->unk05A = arg0->anims->unk010;
    entity->unk058 = arg0->anims->unk011;
    func_800C3BE0(D_801AAA7C);
    func_800BB084(D_801B1940);
    D_801AB3B4 = D_801B1940;
    D_801AB3BC = D_801AB3B4;
    D_801AB3B4 = D_801AB3BC->unk14000;
    D_801AB3C0 = D_801AB3B4;
    D_801AB3B4 = D_801AB3C0->unk14000;
    D_801B177C = D_801AB3B4;
    D_801B1780 = &D_801B177C->unkB600;
    D_801AB3C4 = D_801B1780->unkCC0;
    func_800B2A00(D_801AB614, D_801AB4B4, 88, 4);
    func_800B2A00(D_801AB834, D_801AB624, 52, 10);
    func_800B2A00(D_801AFB74, D_801AB844, 172, 100);
    func_800B2A00(D_801B1704, D_801AFB84, 176, 40);
    return D_801AB4A4;
}
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A0188);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A02D8);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A0384);
void func_801A03A4(void) {
}
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A03AC);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A04A8);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A05A4);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A05DC);
INCLUDE_ASM("asm/ovl/effect_038/nonmatchings/effect_038_entry", func_801A076C);
