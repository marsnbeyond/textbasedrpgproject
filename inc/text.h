/* text.h - ids of every dialogue slot. The words themselves are written in text.c. */
#ifndef TEXT_H
#define TEXT_H

/* =====================  DIALOGUE SLOTS  =====================
 * Every slot below is EMPTY ("") by default, and an empty slot prints nothing.
 * Fill a slot in text.c and it appears in the game at that exact spot, followed
 * by a "press ENTER" pause. There is no length limit except flash memory
 * (about 360 kB of text, see the assignment). Add a new slot: add an ID here
 * (before D_COUNT) and a line in text.c, then call dlg(D_YOURID) in game.c.   */
typedef enum {
    /* title / menus */
    D_TAGLINE, D_HOWTO, D_CREDITS,
    /* character builder (message after the name is entered) */
    D_BUILD_REJECT,
    /* prologue */
    D_INTRO, D_DEAD_GIRL, D_CANNOT_LEAVE, D_OBJECTIVES, D_READY_Q, D_HURRY, D_NOT_READY,
    /* middle of room, desk, closet */
    D_ROOM, D_DESK, D_CLOSET, D_CLOSET_LOCKED,
    /* drawer + lock pick puzzle + diary */
    D_DRAWER_LOCKED, D_LOCK_INTRO, D_LOCK_PIN, D_LOCK_OK, D_LOCK_FAIL,
    D_DRAWER, D_DIARY_1, D_DIARY_2, D_DIARY_3, D_DIARY_4,
    /* laptop + passcode puzzle + timing puzzle + apps */
    D_LAPTOP, D_LAPTOP_LOCKED, D_PASS_HINT, D_PASS_FAIL, D_PASS_OK, D_LAPTOP_LEAVE,
    D_TIMING_INTRO, D_TIMING_HIT, D_TIMING_MISS, D_TIMING_OK, D_TIMING_FAIL,
    D_CAMERA, D_SOCIAL, D_BJ_INTRO, D_BJ_WIN, D_BJ_LEAVE,
    /* closet items + bag */
    D_ITEM_UNIFORM, D_ITEM_KNIFE, D_ITEM_TEES,
    D_BAG_SPOT, D_FAIR, D_BAG_1, D_BAG_2, D_BAG_3, D_BAG_LOCKED,
    /* final puzzle */
    D_Q1, D_Q1_OK, D_Q2, D_Q2_OK, D_Q3, D_Q3_REPLY, D_Q4, D_Q4_OK,
    D_REVEAL, D_YOU, D_EPILOGUE,
    /* win screen */
    D_WIN,
    D_COUNT
} DlgId;

const char *dialogue_text(DlgId id);          /* returns "" for an empty slot */
extern const char *const CLUE_TXT[4];   /* RECALL sentences (from your flowchart) */

#endif
