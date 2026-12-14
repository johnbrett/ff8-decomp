/**
 * @file menucfg.h
 * @brief Symbols and types owned by the menucfg overlay unit.
 *
 * The menucfg overlay draws the config screen: the list of options, their
 * availability flags and the cursor that moves between them. Availability is
 * decided per entry — the memory-card option is hidden when no card responds,
 * and the battle-animation option when no animation is active.
 */
#ifndef MENUCFG_H
#define MENUCFG_H

#include "common.h"

void func_801E6E58(s32 arg0);

#endif /* MENUCFG_H */
