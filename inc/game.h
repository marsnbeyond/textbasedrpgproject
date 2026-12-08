/* game.h - shared game state and the functions the engine and puzzles use. */
#ifndef GAME_H
#define GAME_H
#include <stdint.h>
#include "text.h"

typedef enum { LOC_ROOM = 0, LOC_DESK, LOC_CLOSET } Location;

/* Two playable characters. The character IS the difficulty:
 *   Avery = Easy puzzles      Aryu = Hard puzzles                    */
typedef enum { CH_AVERY = 0, CH_ARYU } Character;

/* clues (shown by RECALL) */
#define CLUE_NAME     0x01
#define CLUE_STUDENT  0x02
#define CLUE_ELLIE    0x04
#define CLUE_CODE     0x08

/* collected items */
#define IT_DIARY    0x01
#define IT_UNIFORM  0x02
#define IT_KNIFE    0x04
#define IT_TEES     0x08
#define IT_BAG      0x10

/* world state */
#define F_DRAWER_OPEN    0x01
#define F_UNLOCKED       0x02   /* laptop unlocked */
#define F_CLOSET_LOCKED  0x04   /* bag opened: closet is off limits forever */
#define F_BAG_SEEN       0x08
#define F_DIARY_READ     0x10
#define F_LAPTOP_USED    0x20

/* puzzles solved */
#define P_LOCKPICK  0x01
#define P_PASSCODE  0x02
#define P_TIMING    0x04
#define P_FINAL     0x08
#define P_BLACKJACK 0x10   /* optional extra */

typedef struct {
    uint8_t   ch;                /* Character: CH_AVERY or CH_ARYU */
    uint8_t   gender;            /* 0 = male, 1 = female */
    char      name[16];
    uint8_t   loc;               /* Location: LOC_ROOM, LOC_DESK or LOC_CLOSET */
    uint8_t   clues, items, flags, puzzles, won;
    uint16_t  score, moves;
} Game;

extern Game game_state;
#define HARD (game_state.ch == CH_ARYU)

void dlg(DlgId d);                       /* print a dialogue slot (nothing if empty) + pause */
void dlg_line(DlgId d);                  /* same, but short and without the pause */
int  ask_choice(int n);                  /* returns 1..n (map/recall/inv/help work here) */
void ask_text(char *buf, int max);       /* free text prompt (same global commands) */
void add_clue(uint8_t mask);
void puzzle_header(const char *name);
void game_start(void);

/* puzzles.c: each returns 1 when solved */
int puzzle_lockpick(void);
int puzzle_passcode(void);
int puzzle_timing(void);
int puzzle_blackjack(void);               /* optional extra, no clue */
int puzzle_final(void);

#endif
