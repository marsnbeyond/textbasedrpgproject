/* puzzles.c - the puzzles: lock pick, passcode, timing click, optional Blackjack, final questions.
 * Avery gets the Easy version of each, Aryu the Hard version (see the HARD macro in game.h). */
#include <stddef.h>
#include "game.h"
#include "io.h"
#include "asm_utils.h"

/* =========================================================================
 *  PUZZLE 1: LOCK PICK   (opens the desk drawer)
 *  Set each pin by choosing its position. The lock says too low / too high.
 *   Avery: 3 pins, positions 1-9,  unlimited picks
 *   Aryu : 5 pins, positions 1-30, only 6 picks per pin (a miss resets the lock)
 * ========================================================================= */
int puzzle_lockpick(void)
{
    int pins  = HARD ? 5 : 3;
    int range = HARD ? 30 : 9;
    int limit = HARD ? 6 : 0;                 /* 0 = unlimited */
    char buf[24];

    puzzle_header("LOCK PICK");
    dlg(D_LOCK_INTRO);
    io_puts("Set every pin. Type a position, or BACK to stop.\n");

    for (int pin = 1; pin <= pins; pin++) {
        int target = (int)(rng_next() % (uint32_t)range) + 1;
        int tries = 0;
        for (;;) {
            io_puts("Pin "); io_putnum(pin); io_puts(" of "); io_putnum(pins);
            io_puts("  (position 1-"); io_putnum(range); io_puts(")");
            if (limit) { io_puts("  picks left: "); io_putnum(limit - tries); }
            io_puts("\n");
            ask_text(buf, (int)sizeof buf);
            if (asm_streq_ci(buf, "back")) return 0;
            int32_t v = asm_parse_uint(buf);
            if (v < 1 || v > range) { io_puts("Choose a position in range.\n"); continue; }
            tries++;
            game_state.moves++;
            if (v == target) { dlg_line(D_LOCK_PIN); io_puts("Pin set.\n"); break; }
            io_puts(v < target ? "too low\n" : "too high\n");
            if (limit && tries >= limit) {
                io_puts("The pick snaps. The lock resets.\n");
                dlg(D_LOCK_FAIL);
                return 0;
            }
        }
    }
    io_puts("The lock opens.\n");
    dlg(D_LOCK_OK);
    game_state.puzzles |= P_LOCKPICK;
    game_state.score += HARD ? 300 : 150;
    return 1;
}

/* =========================================================================
 *  PUZZLE 2: PASSCODE   (unlocks the laptop; the code is in the diary)
 *   Avery: hint shown, tells how many digits are right, unlimited tries
 *   Aryu : hint only after 2 misses, no feedback, 3 tries then locked out
 * ========================================================================= */
#define PASSCODE "1224"

int puzzle_passcode(void)
{
    char buf[24], digits[8];
    int tries = 0;
    int show_hint = !HARD;

    puzzle_header("PASSCODE");
    dlg(D_LAPTOP_LOCKED);
    if (show_hint) dlg(D_PASS_HINT);

    for (;;) {
        io_puts("Enter the 4-digit passcode (or type BACK):\n");
        ask_text(buf, (int)sizeof buf);
        if (asm_streq_ci(buf, "back")) return 0;

        int n = 0;                                   /* accept "12/24" as well as "1224" */
        for (int i = 0; buf[i] && n < 7; i++)
            if (buf[i] >= '0' && buf[i] <= '9') digits[n++] = buf[i];
        digits[n] = '\0';
        if (asm_strlen(digits) != 4) { io_puts("The passcode is exactly 4 digits.\n"); continue; }

        if (asm_streq_ci(digits, PASSCODE)) {
            dlg(D_PASS_OK);
            game_state.flags |= F_UNLOCKED;
            game_state.puzzles |= P_PASSCODE;
            game_state.score += HARD ? 200 : 100;
            return 1;
        }
        tries++;
        game_state.moves++;
        dlg(D_PASS_FAIL);
        if (!HARD) {
            int right = 0;
            for (int i = 0; i < 4; i++) if (digits[i] == PASSCODE[i]) right++;
            io_putnum(right); io_puts(" digit(s) in the right place.\n");
        } else {
            io_puts("Wrong code.\n");
            if (tries == 2 && !show_hint) { dlg(D_PASS_HINT); show_hint = 1; }
            if (tries >= 3) { io_puts("Locked out. Come back later.\n"); return 0; }
        }
    }
}

/* =========================================================================
 *  PUZZLE 3: TIMING CLICK   (unlocks the laptop's camera app)
 *  A cursor sweeps back and forth across a bar. Press ENTER while the
 *  cursor is inside the = zone (the cursor shows as # when it is inside).
 *   Avery: 2 hits needed, wide zone, slow cursor, misses cost nothing
 *   Aryu : 4 hits needed, narrow zone, fast cursor, 3 misses and you fail
 * ========================================================================= */
#define BAR_W 21

static int timing_round(int zone_start, int zone_w, int ms_per_cell)
{
    uint32_t t0 = io_ms();
    int last = -1, pos = 0;
    int period = 2 * (BAR_W - 1);

    for (;;) {
        int p = (int)(((io_ms() - t0) / (uint32_t)ms_per_cell) % (uint32_t)period);
        pos = (p < BAR_W) ? p : period - p;
        if (pos != last) {
            io_putc('\r'); io_putc('[');
            for (int i = 0; i < BAR_W; i++) {
                int in_zone = (i >= zone_start && i < zone_start + zone_w);
                io_putc(i == pos ? (in_zone ? '#' : '|') : (in_zone ? '=' : '-'));
            }
            io_puts("]  ");
            last = pos;
        }
        if (io_kbhit()) {
            (void)asm_uart_getc();
            io_delay_ms(40);                 /* swallow the LF of CR+LF */
            io_flush_input();
            io_puts("\n");
            return pos >= zone_start && pos < zone_start + zone_w;
        }
    }
}

int puzzle_timing(void)
{
    int need  = HARD ? 4 : 2;
    int zone  = HARD ? 3 : 7;
    int speed = HARD ? 60 : 110;
    int allowed_misses = HARD ? 3 : 0;       /* 0 = unlimited */
    int hits = 0, misses = 0;
    char tmp[4];

    puzzle_header("TIMING CLICK");
    dlg(D_TIMING_INTRO);
    io_puts("Press ENTER when the cursor is inside the = zone. Hits needed: ");
    io_putnum(need); io_puts("\nPress ENTER to start.\n");
    io_getline(tmp, (int)sizeof tmp);

    while (hits < need) {
        int zs = (int)(rng_next() % (uint32_t)(BAR_W - zone + 1));
        if (timing_round(zs, zone, speed)) {
            hits++; game_state.moves++;
            io_puts("HIT! ("); io_putnum(hits); io_puts("/"); io_putnum(need); io_puts(")\n");
            dlg_line(D_TIMING_HIT);
        } else {
            misses++; game_state.moves++;
            io_puts("MISS!\n");
            dlg_line(D_TIMING_MISS);
            if (allowed_misses && misses >= allowed_misses) {
                io_puts("Too many misses. The app stays locked.\n");
                dlg(D_TIMING_FAIL);
                return 0;
            }
        }
        io_delay_ms(500);
    }
    io_puts("The app unlocks.\n");
    dlg(D_TIMING_OK);
    game_state.puzzles |= P_TIMING;
    game_state.score += HARD ? 300 : 150;
    return 1;
}

/* =========================================================================
 *  OPTIONAL EXTRA: BLACKJACK   (laptop app, gives no clue, bonus score once)
 *   Avery: win 1 hand, dealer stands on 15
 *   Aryu : win 2 hands, dealer stands on 17
 * ========================================================================= */
typedef struct { int n; int cards[12]; int total; int aces; } Hand;

static int card_value(int c) { return c == 1 ? 11 : (c > 10 ? 10 : c); }

static void hand_add(Hand *h, int c)
{
    if (h->n < 12) h->cards[h->n++] = c;
    h->total += card_value(c);
    if (c == 1) h->aces++;
    while (h->total > 21 && h->aces) { h->total -= 10; h->aces--; }
}

static void hand_print(const char *who, const Hand *h, int hide_second)
{
    static const char *const NAMES[14] = { "?", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };
    io_puts(who);
    for (int i = 0; i < h->n; i++) {
        io_puts("[");
        io_puts((hide_second && i == 1) ? "?" : NAMES[h->cards[i]]);
        io_puts("] ");
    }
    if (!hide_second) { io_puts("= "); io_putnum(h->total); }
    io_puts("\n");
}

static int draw_card(void) { return (int)(rng_next() % 13u) + 1; }

int puzzle_blackjack(void)
{
    static const char *const opts[] = { "Hit (take a card)", "Stand", "Leave the table" };
    int need  = HARD ? 2 : 1;
    int stand = HARD ? 17 : 15;
    int wins  = 0;

    puzzle_header("BLACKJACK (optional, no clue)");
    dlg(D_BJ_INTRO);
    io_puts("Win "); io_putnum(need); io_puts(need == 1 ? " hand" : " hands"); io_puts(" to beat the dealer.\n");

    while (wins < need) {
        Hand p = {0}, d = {0};
        hand_add(&p, draw_card()); hand_add(&d, draw_card());
        hand_add(&p, draw_card()); hand_add(&d, draw_card());
        int bust = 0;

        for (;;) {
            hand_print("Dealer: ", &d, 1);
            hand_print("You:    ", &p, 0);
            if (p.total == 21) break;
            io_puts("TO DO:\n");
            for (int i = 0; i < 3; i++) { io_puts("  "); io_putnum(i + 1); io_puts(") "); io_puts(opts[i]); io_puts("\n"); }
            int c = ask_choice(3);
            if (c == 3) { dlg(D_BJ_LEAVE); return 0; }
            if (c == 2) break;
            hand_add(&p, draw_card());
            if (p.total > 21) { bust = 1; break; }
        }
        if (!bust) while (d.total < stand) hand_add(&d, draw_card());
        hand_print("Dealer: ", &d, 0);
        hand_print("You:    ", &p, 0);

        if (bust)                                   io_puts("Bust. The dealer wins this hand.\n");
        else if (d.total > 21 || p.total > d.total) { io_puts("You win this hand.\n"); wins++; }
        else if (p.total == d.total)                io_puts("Push (tie).\n");
        else                                        io_puts("The dealer wins this hand.\n");
    }
    io_puts("You beat the dealer.\n");
    dlg(D_BJ_WIN);
    if (!(game_state.puzzles & P_BLACKJACK)) {
        game_state.puzzles |= P_BLACKJACK;
        game_state.score += HARD ? 200 : 100;
    }
    return 1;
}

/* =========================================================================
 *  PUZZLE 4 (finale): THE FINAL QUESTIONS
 *   Avery: multiple choice      Aryu: type the answer
 * ========================================================================= */
static int quiz(int n, const char *label, DlgId prompt, const char *const *accept,
                const char *d1, const char *d2)
{
    io_puts("\nFINAL QUESTION "); io_putnum(n); io_puts("/4: "); io_puts(label); io_puts("\n");
    dlg(prompt);

    if (!HARD) {
        const char *opt[3];
        const char *decoy[2] = { d1, d2 };
        int pos = (int)(rng_next() % 3u), j = 0;
        for (int i = 0; i < 3; i++) opt[i] = (i == pos) ? accept[0] : decoy[j++];
        for (int i = 0; i < 3; i++) { io_putnum(i + 1); io_puts(") "); io_puts(opt[i]); io_puts("\n"); }
        return ask_choice(3) - 1 == pos;
    } else {
        char buf[40];
        ask_text(buf, (int)sizeof buf);
        for (int i = 0; accept[i]; i++)
            if (asm_streq_ci(buf, accept[i])) return 1;
        return 0;
    }
}

int puzzle_final(void)
{
    static const char *const A1[] = { "Avery", NULL };
    static const char *const A2[] = { "Student at school", "Student", "A student", NULL };
    static const char *const A4[] = { "Ellie", NULL };
    char buf[40];

    puzzle_header("FINAL QUESTIONS");
    if (!quiz(1, "her name", D_Q1, A1, "Emily", "Ellie")) { return 0; }
    dlg(D_Q1_OK);
    if (!quiz(2, "who she was", D_Q2, A2, "Teacher", "Nurse")) { return 0; }
    dlg(D_Q2_OK);

    io_puts("\nFINAL QUESTION 3/4: why she died (any answer works)\n");
    dlg(D_Q3);
    ask_text(buf, (int)sizeof buf);
    dlg(D_Q3_REPLY);

    if (!quiz(4, "the name of the girl she liked", D_Q4, A4, "Emily", "Avery")) { return 0; }
    dlg(D_Q4_OK);
    dlg(D_REVEAL);
    dlg(D_YOU);
    dlg(D_EPILOGUE);

    game_state.puzzles |= P_FINAL;
    game_state.score += HARD ? 500 : 250;
    return 1;
}
