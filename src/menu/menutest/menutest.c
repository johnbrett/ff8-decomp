#include "common.h"
#include "cd.h"
#include "game.h"
#include "numstr.h"
#include "ui/dialog.h"
#include "ui/font.h"
#include "ui/text.h"
#include "menumain3.h"
#include "overlay.h"
#include "snd_sfx.h"
#include "memlayout.h"
#include "menu.h"
#include "menumain.h"
#include "menumain2.h"
#include "menumain2b.h"
#include "menutest.h"
#include "gamestate.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "ui/display.h"

/**
 * @brief Test menu task state, allocated by func_801F179C.
 *
 * The first 0x10 bytes belong to the menumain allocator (task links and the
 * tick/draw callbacks).
 */
typedef struct {
    /** 0x00 */ u8 pad00[0x10];
    /* 0x10 */ u16 state;
    /* 0x12 */ u8 pad12[0xE];
    /* 0x20 */ u8 *text;         /**< Text drawn centred in the bottom panel. */
    /* 0x24 */ s16 intensity;    /**< Menu color intensity. */
    /* 0x26 */ s16 score;        /**< Questions answered correctly. */
    /* 0x28 */ u8 pad28[2];
    /* 0x2A */ s16 scroll;       /**< Scroll position, looked up in the g_menuEasingTable falloff table. */
    /* 0x2C */ u8 levelPicked;   /**< 1 when the tutorial menu picked a level (func_801E28D4() != 0xFF). */
    /* 0x2D */ u8 level;         /**< Test level, 0-based. */
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 choice;        /**< Choice under the cursor: 0 = Yes, 1 = No. */
} TestMenuState;

/** @brief Number of SeeD test levels. */
#define TEST_LEVEL_COUNT 30

/**
 * @brief mngrp.bin slice holding level 1's questions; level n is this plus n.
 *
 * Each level's slice is a TestQuestionTable.
 */
#define TEST_FIRST_SLICE 0x60

/**
 * @brief A level's questions: a count, then each TestQuestion's byte offset from
 *        the start of the table (the layout of menumain's D_801F8BB8 text table too).
 */
typedef struct {
    u16 count;
    u16 offsets[1];
} TestQuestionTable;

/** @brief A SeeD test question, one entry of a TestQuestionTable. */
typedef struct {
    u8 answer;   /**< Correct answer: 0 = Yes, 1 = No. */
    u8 text[1];  /**< Question text in FF8 encoding; a 0x0B marker precedes each choice. */
} TestQuestion;

/** @brief Position func_801E59B4 records for a choice marker, relative to the text origin. */
typedef struct {
    s16 x;
    s16 y;
    s16 choice;  /**< Choice the marker belongs to: its code minus 0x20. */
    s16 pad06;
} TestChoiceMark;

extern s16 g_testChoiceCount;
extern u8 g_testAnswer;
extern s32 D_801E7ACC[3];
extern u8 D_801E7ADC[];
extern u8 g_testQuestionText[];
extern u8 g_testHeaderText[];
extern TestChoiceMark g_testChoiceMarks[];
extern u8 D_801FABD4;
extern u8 D_801E69B8[];

/** Center offset: maxW = width, tw = (maxW - tw) / 2 */
#define CalcCenter(maxW, tw, w) \
    do { (maxW) = (w); (tw) = ((maxW) - (tw)) / 2; break; } while (1)

static void func_801E5D18(s32 arg0, s32 index);
static void func_801E5D74(TestMenuState *state);

/** @brief Look up string @p a0 in menu text category 0xD. */
u8 *func_801E5800(s32 a0) {
    return GetMenuText(1, 0xD, a0, 0);
}

/**
 * Places the cursor on choice @c state->choice: its g_testChoiceMarks position
 * from the text origin (0x22, 0x23), slid left by the g_menuEasingTable falloff of
 * @c state->scroll, passed to DrawMenuHandPointer.
 * @param a0 Display mode parameter (passed through to DrawMenuHandPointer)
 * @param state Test menu state.
 */
void func_801E582C(s32 a0, TestMenuState *state) {
    TestChoiceMark *marks = g_testChoiceMarks;
    s32 idx = state->choice;
    s32 scroll = state->scroll;
    s32 x;
    s32 y;
    s32 v0;
    s32 v1;

    x = marks[idx].x; // load and add kept apart so the loads go straight into t0/a3
    y = marks[idx].y;
    x += 0x22;
    y += 0x23;
    if (scroll < 0) scroll += 0x3F;
    v1 = g_menuEasingTable[scroll >> 6];
    v0 = (v1 * 3) << 7;
    if (v0 < 0) v0 += 0xFFF;
    DrawMenuHandPointer(a0, 0, x - (v0 >> 12), y);
}

/**
 * Decodes a string using func_801F7A54 key and intToDecStringShort/replaceLeadingZeros,
 * then copies it to D_801E7ADC via CopyString.
 */
void func_801E58B8(void) {
    u8 buf[0x20];
    u8 *p = buf;
    s32 v0;

    v0 = func_801F7A54();
    if (v0 == 0x1F) {
        CopyString(D_801E7ADC, func_801F6AFC(0x39));
        return;
    }
    v0 = func_801F7A54();
    intToDecStringShort(v0, p, 1);
    replaceLeadingZeros(p, 4, 1, 0x10);
    if (*p == 0x10) {
        s32 c = 0x10;
        do {
            p++;
        } while (*p == c);
    }
    {
        u8 *q = p;
        if (*p != 0) {
            do {
                v0 = getMenuString(0xB)[1] + 0xFF;
                *q += v0;
                q++;
            } while (*q != 0);
        }
    }
    CopyString(D_801E7ADC, p);
}

static s32 func_801E59B4(u8 *arg0, u8 *arg1, TestChoiceMark *arg2) {
    s32 ch;
    u8 *name;
    u8 *pName;
    u8 *tempGp;
    u8 *buf;
    u8 *savedGp;
    s32 ret;
    u8 *pos;
    u8 buffer[64];
    s32 count;
    s32 x;
    s32 y;

    y = x = count = 0;

    GP_SAVE_SCRATCH(tempGp);
    savedGp = tempGp;
    GP_ALLOC(buf, DIALOG_MSG_BUF_SIZE);

    if (arg0 != NULL) {
        while (1) {
            if (arg0 == NULL) {
                break;
            }

            decodeMessage(arg0, buf, -1);
            arg0 = nextMessageLine(arg0);
            pos = buf;

            while (1) {
                ch = *pos++;

                if (ch == MSG_NEW_PAGE || ch == MSG_NEW_PAGE_MARKED || ch == MSG_END) {
                    goto end;
                }

                if (ch == 10) {
                    ch = *pos++;
                    name = buffer;
                    switch (ch) {
                    case 0x21:
                        intToDecStringShort(D_801E7ACC[2], name, 1);
                        break;
                    case 0x22:
                        intToDecStringShort(D_801E7ACC[1], name, 1);
                        break;
                    case 0x26:
                        name = D_801E7ADC;
                        goto copy;
                    case 0x20:
                        intToDecStringShort(D_801E7ACC[0], name, 1);
                        break;
                    }
                    replaceLeadingZeros(name, 4, 1, 16);
                    while (*name == 16) {
                        name++;
                    }
                    for (pName = name; *pName != MSG_END; pName++) {
                        u8 tmp = getMenuString(11)[1] + 255;

                        *pName += tmp;
                    }
copy:
                    while (*name != MSG_END) {
                        *arg1++ = *name++;
                    }
                    continue;
                }

                if (ch == 11) {
                    s32 tmp = *pos++;

                    count++;
                    arg2->x = x;
                    arg2->y = y;
                    arg2->choice = tmp - 0x20;
                    arg2++;
                    continue;
                }

                *arg1++ = ch;
                if (ch >= 25) {
                    s32 val;

                    if (ch >= 32) {
                        val = ch - 32;
                    } else if (ch < 28) {
                        val = ch * 224;
                        *arg1++ = *pos;
                        val += *pos++;
                        val -= 5408;
                    } else {
                        val = ch * 224;
                        *arg1++ = *pos;
                        val += *pos++;
                        val -= 6304;
                        val |= 1024;
                    }
                    x += getNibbleValue(val);
                } else if (ch == MSG_NEWLINE) {
                    x = 0;
                    y += DIALOG_LINE_HEIGHT;
                    break;
                } else if (ch < 16) {
                    *arg1++ = *pos;
                    if (ch == MSG_CMD_ICON) {
                        ch = *pos++;
                        x += getIconWidth(func_8002C734(ch));
                        x++;
                    } else {
                        pos++;
                    }
                }
            }
        }
    }
end:
    *arg1 = MSG_END;
    GP_FREE(DIALOG_MSG_BUF_SIZE);
    GP_RESTORE_RET(savedGp, ret);
    return count;
}

/**
 * @brief Lay out question @p index of a level's @p table: its answer goes to
 *        g_testAnswer, its text to g_testQuestionText, its choice markers to
 *        g_testChoiceMarks and their count to g_testChoiceCount.
 * @param index Question to lay out.
 */
static void func_801E5D18(s32 arg0, s32 index) {
    union {
        /** 0x00 */ s32 unk0;
        /** 0x00 */ TestQuestionTable *table;
        /** 0x00 */ TestQuestion *question;
    } unk;

    unk.unk0 = arg0;
    unk.unk0 += unk.table->offsets[index];
    g_testAnswer = unk.question->answer;
    g_testChoiceCount = func_801E59B4(unk.question->text, g_testQuestionText, g_testChoiceMarks);
}

/**
 * Menu test state machine — drives all menu navigation and display logic.
 * Uses a 28-case switch on @c state->state, with cases
 * handling: initial display (0), VSync wait (1), page transition checks (2),
 * resource allocation (3,6), fade-in animation (4,7,10,15), input polling (5,8,11),
 * text decode (9), scroll animation (13,14,19,20,25,26), page navigation (16,17),
 * confirmation (21,22), and cleanup/exit (27).
 * Reads input via func_801F0948/pollCdReadStatus, fades @c intensity, moves
 * @c scroll, tracks @c level, @c unk2E and @c choice, counts @c score, sets
 * @c text, and dispatches rendering via func_801E582C, func_801E5D18,
 * func_801E58B8, func_801F6800.
 * @param state Test menu state (s1 = state, s2 = &state->state, s3/s0 from g_menuDisplayCfg)
 */
static void func_801E5D74(TestMenuState *state) {
    u16 *statePtr = &state->state;
    u16 repeat = g_menuDisplayCfg.inputRepeat;
    u16 input = g_menuDisplayCfg.inputNew;
    u16 next = *statePtr;
    s32 index;

restart:
    switch (next) {
    case 0:
        *statePtr = 1;
        break;
    case 1:
        if (pollCdReadStatus() == CD_READ_IDLE) {
            *statePtr = 2;
        }
        break;
    case 2:
        if (state->levelPicked == 1) {
            next = 17;
        } else if (state->level >= TEST_LEVEL_COUNT) {
            next = 3;
        } else if (func_801F7A54() == 0x1F) {
            next = 9;
        } else if (D_801FABD4 < state->level + 1) {
            next = 6;
        } else {
            next = 14;
        }
        goto restart;
    case 3:
        state->text = func_801E5800(0x21);
        func_801E5D18(MENU_IMAGE_ADDR, 5);
        state->choice = 0;
        *statePtr = 4;
        break;
    case 4:
        state->intensity += 0x100;
        if (state->intensity >= BRIGHTNESS_NORMAL) {
            state->intensity = BRIGHTNESS_NORMAL;
            *statePtr = 5;
        }
        func_801E582C(1, state);
        break;
    case 6:
        D_801E7ACC[0] = D_801FABD4;
        D_801E7ACC[1] = state->level;
        state->text = func_801E5800(0x21);
        func_801E5D18(MENU_IMAGE_ADDR, 10);
        state->choice = 0;
        *statePtr = 7;
        break;
    case 7:
        state->intensity += 0x100;
        if (state->intensity >= BRIGHTNESS_NORMAL) {
            state->intensity = BRIGHTNESS_NORMAL;
            *statePtr = 8;
        }
        func_801E582C(1, state);
        break;
    case 9:
        func_801E58B8();
        func_801E5D18(MENU_IMAGE_ADDR, 6);
        state->choice = 1;
        *statePtr = 10;
        break;
    case 10:
        state->intensity += 0x100;
        if (state->intensity >= BRIGHTNESS_NORMAL) {
            state->intensity = BRIGHTNESS_NORMAL;
            *statePtr = 11;
        }
        func_801E582C(1, state);
        break;
    case 11:
        state->choice = func_801F6800(repeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (input & PADRdown) {
            sendSpuCommand(2);
            if (state->choice == 0) {
                *statePtr = 12;
            } else {
                *statePtr = 24;
            }
        }
        if (input & PADRup) {
            sendSpuCommand(3);
            *statePtr = 24;
        }
        break;
    case 12:
        func_801E5D18(MENU_IMAGE_ADDR, 7);
        state->choice = 0;
        *statePtr = 13;
        break;
    case 13:
        state->choice = func_801F6800(repeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (input & PADRdown) {
            sendSpuCommand(2);
            if (state->choice == 0) {
                *statePtr = 24;
            } else {
                *statePtr = 14;
            }
        }
        if (input & PADRup) {
            sendSpuCommand(3);
            *statePtr = 24;
        }
        break;
    case 14:
        state->choice = 0;
        D_801E7ACC[0] = state->level;
        D_801E7ACC[1] = state->level + 1;
        func_801E5D18(MENU_IMAGE_ADDR, state->level != 0);
        *statePtr = 15;
        break;
    case 15:
        state->intensity += 0x100;
        if (state->intensity >= BRIGHTNESS_NORMAL) {
            state->intensity = BRIGHTNESS_NORMAL;
            *statePtr = 16;
        }
        func_801E582C(1, state);
        break;
    case 16:
        state->choice = func_801F6800(repeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (input & PADRdown) {
            sendSpuCommand(2);
            if (state->choice != 0) {
                *statePtr = 24;
            } else {
                D_801E7ACC[0] = state->level + 1;
                func_801E59B4(func_801E5800(0x13), g_testHeaderText, g_testChoiceMarks);
                *statePtr = 18;
            }
        }
        if (input & PADRup) {
            sendSpuCommand(3);
            *statePtr = 24;
        }
        break;
    case 17:
        D_801E7ACC[0] = state->level;
        D_801E7ACC[1] = state->level + 1;
        state->intensity += 0x100;
        state->choice = 0;
        if (state->intensity >= BRIGHTNESS_NORMAL) {
            state->intensity = BRIGHTNESS_NORMAL;
            *statePtr = 18;
        }
        break;
    case 18:
        state->choice = 0;
        state->text = func_801E5800(0x1B);
        func_801E5D18(MENU_SUBOVERLAY_ADDR, state->unk2E);
        state->scroll = 0;
        *statePtr = 19;
        func_801E582C(1, state);
        break;
    case 19:
        state->scroll -= 0x200;
        if (state->scroll <= 0 || repeat != 0) {
            state->scroll = 0;
            func_801E582C(1, state);
            next = *statePtr = 20;
            goto restart;
        }
        func_801E582C(1, state);
        break;
    case 20:
        *statePtr = 21;
    case 21:
        state->choice = func_801F6800(repeat, g_testChoiceCount, state->choice);
        func_801E582C(1, state);
        if (input & PADRdown) {
            sendSpuCommand(2);
            if (state->choice == g_testAnswer) {
                state->score++;
            }
            state->unk2E++;
            if (state->unk2E >= 10) {
                *statePtr = 22;
            } else {
                *statePtr = 18;
            }
        }
        break;
    case 22:
        state->choice = 0;
        state->text = func_801E5800(0x21);
        if (state->score == 10) {
            D_801E7ACC[0] = state->level + 1;
            playSoundEffect(0x16);
            playSoundEffect(0x17);
            playSoundEffect(0x18);
            if (state->levelPicked == 0) {
                g_gameState.mainData.tutoEntryCount++;
                if (func_801F7A54() != 0x1F) {
                    index = 2;
                    func_801F7AD4(func_801F7A54() + 1);
                } else {
                    index = 3;
                }
                func_801E58B8();
            } else {
                index = 8;
            }
        } else {
            sendSpuCommand(5);
            D_801E7ACC[0] = state->score * 10;
            index = state->levelPicked ? 9 : 4;
        }
        func_801E5D18(MENU_IMAGE_ADDR, index);
        func_801E582C(1, state);
        *statePtr = 23;
        break;
    case 5:
    case 8:
    case 23:
        func_801E582C(1, state);
        if (input & PADRdown) {
            sendSpuCommand(2);
            *statePtr = 24;
        }
        break;
    case 24:
        *statePtr = 25;
    case 25:
        state->intensity -= 0x100;
        if (state->intensity <= 0) {
            state->intensity = 0;
            *statePtr = 26;
        }
        func_801E582C(1, state);
        break;
    case 26:
        if (pollCdReadStatus() == CD_READ_IDLE) {
            *statePtr = 27;
        }
        break;
    case 27: {
        void *task = state;

        func_801F18FC(task);
        func_801F0BB0();
        break;
    }
    }
    func_801F1DB0(state->intensity);
    setTextBrightness(state->intensity);
    func_801F0948(state->intensity);
}

/**
 * Sets up a GPU frame with centered text display for the header area.
 * Measures text width via measureMessage, centers it within 0xF4 pixels,
 * draws via drawMessageText, configures g_menuDisplayCfg display struct
 * (0x18, 0x6, 0xF4, 0x16), and submits via DrawMenuWindow.
 * @param a0 Display list pointer
 * @param a1 OT pointer
 * @return Result of DrawMenuWindow
 */
void *func_801E64B4(P_TAG *a0, SPRT *a1) {
    u8 *text = g_testHeaderText;
    s32 maxW;
    s32 v0;
    s32 buf;

    v0 = measureMessage(text);
    CalcCenter(maxW, v0, 0xF4); // the macro's do/break/while(1) shape puts maxW in s3
    drawMessageText(a0, v0 + 0x18, 0xC, text);
    g_menuDisplayCfg.iconType = 0;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = 24;
    g_menuDisplayCfg.windowBackgroundRect.y = 6;
    g_menuDisplayCfg.windowBackgroundRect.w = maxW;
    g_menuDisplayCfg.windowBackgroundRect.h = 22;
    a1 = DrawMenuWindow(a0, a1, ONE, g_menuTint[MENU_TINT_NORMAL]);
    return a1;
}

/**
 * Sets up GPU display for the scrollable text body area.
 * Computes scroll offset from g_menuEasingTable animation table (same pattern as
 * func_801E582C), draws text at the scroll-adjusted X position via drawMessageText,
 * then configures two g_menuDisplayCfg display regions:
 * first (0x1C, 0x21, 0x148, 0x9F) submitted via func_801EF800,
 * second (0x18, 0x1D, 0x150, 0xA7) submitted via DrawMenuWindow.
 * @param state Test menu state.
 * @param a1 Display list pointer
 * @param a2 OT pointer
 * @return Result of DrawMenuWindow
 */
void *func_801E6570(TestMenuState *state, P_TAG *a1, DR_AREA *a2) {
    s32 x = 0x22;
    MenuDisplayConfig *cfg = &g_menuDisplayCfg;
    s32 scroll = state->scroll;
    s32 v0;
    s32 v1;

    if (scroll < 0) scroll += 0x3F;
    v1 = g_menuEasingTable[scroll >> 6]; // own variable: puts the lhu result in v0 for the multiply
    v0 = (v1 * 3) << 7;
    if (v0 < 0) v0 += 0xFFF;
    x -= v0 >> 12;

    a2 = func_801EF8D8(a1, a2);
    drawMessageText(a1, x, 0x23, g_testQuestionText);

    cfg->windowBackgroundRect.x = 28;
    cfg->windowBackgroundRect.y = 33;
    cfg->windowBackgroundRect.w = 328;
    cfg->windowBackgroundRect.h = 159;
    a2 = func_801EF800(a1, a2, &cfg->windowBackgroundRect);

    cfg->iconType = 0;
    cfg->iconSubType = 0;
    cfg->windowBackgroundRect.x = 24;
    cfg->windowBackgroundRect.y = 29;
    cfg->windowBackgroundRect.w = 336;
    cfg->windowBackgroundRect.h = 167;
    return DrawMenuWindow(a1, a2, ONE, g_menuTint[MENU_TINT_NORMAL]);
}

/**
 * Sets up GPU display for a secondary text area, similar to func_801E64B4.
 * Centers @c state->text within 0x150 pixels, draws via drawMessageText
 * at Y=0xC8, configures g_menuDisplayCfg (0x18, 0xC4, 0x150, 0x14), and submits
 * via DrawMenuWindow.
 * @param state Test menu state.
 * @param a1 Display list pointer
 * @param a2 OT pointer
 * @return Result of DrawMenuWindow
 */
void *func_801E66A8(TestMenuState *state, P_TAG *a1, SPRT *a2) {
    s32 maxW;
    s32 v0;

    v0 = measureMessage(state->text);
    CalcCenter(maxW, v0, 0x150);
    drawMessageText(a1, v0 + 0x18, 0xC8, state->text);
    g_menuDisplayCfg.iconType = 0;
    g_menuDisplayCfg.iconSubType = 0;
    g_menuDisplayCfg.windowBackgroundRect.x = 24;
    g_menuDisplayCfg.windowBackgroundRect.y = 196;
    g_menuDisplayCfg.windowBackgroundRect.w = maxW;
    g_menuDisplayCfg.windowBackgroundRect.h = 20;
    a2 = DrawMenuWindow(a1, a2, ONE, g_menuTint[MENU_TINT_NORMAL]);
    return a2;
}

/**
 * Sets up menu display rendering pipeline.
 * @param state Test menu state.
 * @param a1 Display buffer 1
 * @param a2 Display buffer 2
 * @return Final display buffer pointer from func_801F1B10
 */
void *func_801E6760(TestMenuState *state, P_TAG *a1, void *a2) {
    void *v0;

    func_801F1AFC();
    setMenuBrightness(state->intensity);
    setNextPageMarkerBrightness(state->intensity);
    v0 = func_801E64B4(a1, a2);
    v0 = func_801E6570(state, a1, v0);
    v0 = func_801E66A8(state, a1, v0);
    func_801F1B10();
    return v0;
}

/**
 * @brief Test menu overlay entry: allocate the task state and run its first tick.
 *
 * func_801E5D74 is the task's tick callback and func_801E6760 its draw
 * callback. Runs the level the player picked in the tutorial menu, or level
 * tutoEntryCount when none was picked (func_801E28D4() returns
 * 0xFF), and loads that level's questions.
 */
void func_801E67F0(void) {
    TestMenuState *state;
    s32 v0;
    u8 *text;

    state = func_801F179C(func_801E5D74, func_801E6760);
    func_801F0948(0);
    func_801F5440();
    do {
        v0 = pollCdReadStatus();
    } while (v0 != 0);
    if (state == NULL) {
        return;
    }
    state->score = 0;
    func_801F1D34(D_801E69B8);
    func_801F1DB0(0);
    v0 = func_801E28D4();
    if (v0 == 0xFF) {
        state->levelPicked = 0;
        state->level = g_gameState.mainData.tutoEntryCount;
        text = func_801E5800(0x11);
        func_801E59B4(text, g_testHeaderText, g_testChoiceMarks);
        text = func_801E5800(0x1A);
    } else {
        state->levelPicked = 1;
        v0 = func_801E28D4();
        state->level = v0;
        D_801E7ACC[0] = state->level;
        D_801E7ACC[1] = state->level + 1;
        text = func_801E5800(0x16);
        func_801E59B4(text, g_testHeaderText, g_testChoiceMarks);
        text = func_801E5800(0x1B);
    }
    state->text = text;
    state->unk2E = 0;
    state->score = 0;
    g_testQuestionText[0] = 0;
    if (state->level < TEST_LEVEL_COUNT) {
        loadSubOverlay(state->level + TEST_FIRST_SLICE, MENU_SUBOVERLAY_ADDR);
    }
    state->scroll = 0;
    func_801E5D74(state);
}
