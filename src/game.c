/* game.c - game engine: menus, rooms (middle of the room, desk, closet), map, RECALL clue log,
 * inventory, and the character builder / select screens. Puzzle logic is in puzzles.c. */
#include <string.h>
#include "game.h"
#include "io.h"
#include "art.h"
#include "hw.h"
#include "asm_utils.h"

Game game_state;

static const uint8_t CLUE_MASK[4] = { CLUE_NAME, CLUE_STUDENT, CLUE_ELLIE, CLUE_CODE };

/* ======================= printing helpers ======================= */
void dlg(DlgId d)
{
    const char *s = dialogue_text(d);
    if (s[0] == '\0') return;                 /* empty slot: print nothing */
    io_puts(s); io_puts("\n");
    io_pause();
}

static void header(const char *name)
{
    io_puts("\n=========== LOCATION: "); io_puts(name); io_puts(" ===========\n");
}

void dlg_line(DlgId d)
{
    const char *s = dialogue_text(d);
    if (s[0] == '\0') return;
    io_puts(s); io_puts("\n");
}

void puzzle_header(const char *name)
{
    io_puts("\n---------- PUZZLE: "); io_puts(name); io_puts(" ----------\n");
}

static void collect(uint8_t mask, const char *name)
{
    if (game_state.items & mask) return;
    game_state.items |= mask;
    io_puts(">> COLLECTED: "); io_puts(name); io_puts("\n");
}

void add_clue(uint8_t mask)
{
    if (game_state.clues & mask) return;
    game_state.clues |= mask;
    for (int i = 0; i < 4; i++)
        if (CLUE_MASK[i] == mask) { io_puts("[RECALL updated] "); io_puts(CLUE_TXT[i]); io_puts("\n"); }
}

/* ======================= MAP ======================= */
/* 1/2/3 = player marker (closet/room/desk)   4 = closet   5 = laptop
 * 6 = drawer/diary   7 = bag (only after it has been seen)             */
static const char *const MAP_ROWS[] = {
    "+--------------+---------------------+--------------+",
    "|    CLOSET    |   MIDDLE OF ROOM    |     DESK     |",
    "|              |                     |              |",
    "|      4       |      (the bed)      |   5     6    |",
    "|              |                     |              |",
    "|      7       |                     |              |",
    "|      1       |          2          |      3       |",
    "+--------------+---------------------+--------------+",
};
#define MAP_ROW_COUNT ((int)(sizeof MAP_ROWS / sizeof MAP_ROWS[0]))

static char map_char(char c)
{
    switch (c) {
    case '1': return game_state.loc == LOC_CLOSET ? '@' : ' ';
    case '2': return game_state.loc == LOC_ROOM   ? '@' : ' ';
    case '3': return game_state.loc == LOC_DESK   ? '@' : ' ';
    case '4': return (game_state.items & IT_UNIFORM) ? 'x' : 'C';
    case '5': return (game_state.flags & F_LAPTOP_USED) ? 'x' : 'L';
    case '6': return (game_state.flags & F_DIARY_READ) ? 'x' : 'D';
    case '7': return (game_state.flags & F_BAG_SEEN) ? ((game_state.flags & F_CLOSET_LOCKED) ? 'x' : 'B') : ' ';
    default:  return c;
    }
}

static void show_map(void)
{
    io_puts("\n");
    for (int r = 0; r < MAP_ROW_COUNT; r++) {
        for (const char *p = MAP_ROWS[r]; *p; p++) io_putc(map_char(*p));
        io_puts("\n");
    }
    io_puts("@ you  C closet  L laptop  D drawer/diary  B bag  x already searched\n");
}

static void show_recall(void)
{
    int any = 0;
    io_puts("\n---- RECALL ----\n");
    for (int i = 0; i < 4; i++)
        if (game_state.clues & CLUE_MASK[i]) { io_puts(" - "); io_puts(CLUE_TXT[i]); io_puts("\n"); any = 1; }
    if (!any) io_puts("(nothing yet)\n");
}

static void show_inventory(void)
{
    static const struct { uint8_t m; const char *n; } IT[] = {
        { IT_DIARY, "Diary" }, { IT_UNIFORM, "School uniform" }, { IT_KNIFE, "Pocket knife" },
        { IT_TEES, "Band tees" }, { IT_BAG, "Bag" } };
    int any = 0;
    io_puts("\n---- ITEMS ----\n");
    for (unsigned i = 0; i < sizeof IT / sizeof IT[0]; i++)
        if (game_state.items & IT[i].m) { io_puts(" - "); io_puts(IT[i].n); io_puts("\n"); any = 1; }
    if (!any) io_puts("(nothing yet)\n");
}

/* ======================= input with global commands ======================= */
/* Presentation shortcut: typing "cheat" at any prompt reveals every clue at once. */
static void demo_shortcut(void)
{
    io_puts("\n[demo shortcut] revealing every clue\n");
    add_clue(CLUE_NAME);
    add_clue(CLUE_STUDENT);
    add_clue(CLUE_ELLIE);
    add_clue(CLUE_CODE);
}

static int try_global(const char *s)
{
    if (asm_streq_ci(s, "cheat")) { demo_shortcut(); return 1; }
    if (asm_streq_ci(s, "map")    || asm_streq_ci(s, "m")) { show_map();       return 1; }
    if (asm_streq_ci(s, "recall") || asm_streq_ci(s, "r")) { show_recall();    return 1; }
    if (asm_streq_ci(s, "inv")    || asm_streq_ci(s, "i")) { show_inventory(); return 1; }
    if (asm_streq_ci(s, "help")   || asm_streq_ci(s, "h")) {
        io_puts("\nCOMMANDS (type at any prompt): map, recall, inv, help\n"
                "Otherwise type the number of your choice.\n");
        return 1;
    }
    return 0;
}

void ask_text(char *buf, int max)
{
    for (;;) {
        io_puts("> ");
        io_getline(buf, max);
        if (try_global(buf)) continue;
        return;
    }
}

int ask_choice(int n)
{
    char buf[24];
    for (;;) {
        io_puts("> ");
        io_getline(buf, (int)sizeof buf);
        if (try_global(buf)) continue;
        int32_t v = asm_parse_uint(buf);
        if (v >= 1 && v <= n) { game_state.moves++; return (int)v; }
        io_puts("Type one of the numbers shown, or: map, recall, inv, help\n");
    }
}

static int menu(int n, const char *const *labels)
{
    io_puts("TO DO:\n");
    for (int i = 0; i < n; i++) {
        io_puts("  "); io_putnum(i + 1); io_puts(") "); io_puts(labels[i]); io_puts("\n");
    }
    return ask_choice(n);
}

/* ======================= AREAS ======================= */
static void do_laptop(void)
{
    static const char *const l1[] = { "Look through it", "Leave it alone" };
    static const char *const l2[] = { "Open the camera app", "Open social media", "Play Blackjack (optional extra)", "Close the laptop" };

    header("LAPTOP");
    dlg(D_LAPTOP);
    if (menu(2, l1) == 2) { dlg(D_LAPTOP_LEAVE); return; }      /* stay at the desk */

    if (!(game_state.flags & F_UNLOCKED))
        if (!puzzle_passcode()) return;                          /* failed: back to the desk */
    game_state.flags |= F_LAPTOP_USED;

    for (;;) {
        header("LAPTOP APPS");
        io_puts(ART_LAPTOP);
        int c = menu(4, l2);
        if (c == 1) {
            if (!(game_state.puzzles & P_TIMING) && !puzzle_timing()) continue;
            dlg(D_CAMERA);
            add_clue(CLUE_ELLIE);
        } else if (c == 2) {
            dlg(D_SOCIAL);                                       /* no clue */
        } else if (c == 3) {
            puzzle_blackjack();                                  /* optional extra */
        } else {
            game_state.loc = LOC_ROOM;
            return;
        }
    }
}

static void do_drawer(void)
{
    static const char *const l[] = { "Grab the diary", "Close the drawer" };

    header("DRAWER");
    if (!(game_state.flags & F_DRAWER_OPEN)) {
        dlg(D_DRAWER_LOCKED);
        if (!puzzle_lockpick()) return;                          /* failed: back to the desk */
        game_state.flags |= F_DRAWER_OPEN;
    }
    dlg(D_DRAWER);
    if (game_state.flags & F_DIARY_READ) { io_puts("(The diary is already collected.)\n"); return; }
    if (menu(2, l) == 2) return;

    collect(IT_DIARY, "Diary");
    dlg(D_DIARY_1);
    dlg(D_DIARY_2);
    add_clue(CLUE_CODE);
    dlg(D_DIARY_3);
    dlg(D_DIARY_4);
    add_clue(CLUE_NAME);
    game_state.flags |= F_DIARY_READ;
    game_state.loc = LOC_ROOM;
}

static void do_desk(void)
{
    static const char *const l[] = { "Search the laptop", "Search the drawer", "Go back to the middle of the room" };

    header("DESK");
    dlg(D_DESK);
    int c = menu(3, l);
    if (c == 1)      do_laptop();
    else if (c == 2) do_drawer();
    else             game_state.loc = LOC_ROOM;
}

static void do_closet(void)
{
    static const char *const l1[] = { "Examine further", "Close the closet" };
    static const char *const l2[] = { "Open the bag", "Leave it alone" };

    for (;;) {
        header("CLOSET");
        io_puts(ART_CLOSET);
        dlg(D_CLOSET);
        collect(IT_UNIFORM, "School uniform");  dlg(D_ITEM_UNIFORM);   add_clue(CLUE_STUDENT);
        collect(IT_KNIFE,   "Pocket knife");    dlg(D_ITEM_KNIFE);
        collect(IT_TEES,    "Band tees");       dlg(D_ITEM_TEES);

        if (menu(2, l1) == 2) { game_state.loc = LOC_ROOM; return; }

        game_state.flags |= F_BAG_SEEN;
        dlg(D_BAG_SPOT);
        if (menu(2, l2) == 2) { dlg(D_FAIR); continue; }         /* back to the start of the closet */

        dlg(D_BAG_1);
        dlg(D_BAG_2);
        dlg(D_BAG_3);
        collect(IT_BAG, "Bag (no clue inside)");
        dlg(D_BAG_LOCKED);
        game_state.flags |= F_CLOSET_LOCKED;
        game_state.loc = LOC_ROOM;
        return;
    }
}

/* the "are you ready to guess who she is?" decision (prologue and room) */
static void try_guess(void)
{
    static const char *const yn[] = { "Yes, guess now", "No, keep searching" };
    puzzle_header("GUESS WHO SHE IS");
    dlg(D_READY_Q);
    if (menu(2, yn) == 2) { dlg(D_HURRY); return; }
    if (puzzle_final()) game_state.won = 1; else dlg(D_NOT_READY);
}

static void do_room(void)
{
    static const char *const l[] = { "Search the desk", "Search the closet", "Guess who she is" };

    header("MIDDLE OF THE ROOM");
    dlg(D_ROOM);
    int c = menu(3, l);
    if (c == 1) {
        game_state.loc = LOC_DESK;
    } else if (c == 2) {
        if (game_state.flags & F_CLOSET_LOCKED) { io_puts("The closet is locked for good.\n"); dlg(D_CLOSET_LOCKED); }
        else game_state.loc = LOC_CLOSET;
    } else {
        try_guess();
    }
}

/* ======================= SET-UP SCREENS ======================= */
static void win_screen(void)
{
    io_cls();
    io_puts(ART_WIN);
    io_puts("\n*** YOU WIN ***\n");
    dlg(D_WIN);
    io_puts("Player: "); io_puts(game_state.name); io_puts(game_state.gender ? " (Female)" : " (Male)");
    io_puts("\nCharacter: "); io_puts(game_state.ch == CH_AVERY ? "Avery (Easy)" : "Aryu (Hard)");
    io_puts("\nPuzzles solved: ");
    {
        int solved = 0;
        for (uint8_t m = game_state.puzzles; m; m >>= 1) solved += m & 1u;
        io_putnum(solved);
    }
    io_puts("\nScore: ");   io_putnum(game_state.score);
    io_puts("   Moves: ");  io_putnum(game_state.moves);
    io_puts("\n");
    io_pause();
}

static void character_builder(void)
{
    static const char *const sex[] = { "Male", "Female" };
    char buf[16];

    io_cls();
    io_puts("=========== CHARACTER BUILDER ===========\n");
    io_puts(ART_ANGEL);
    io_puts("Pick your gender.\n");
    game_state.gender = (uint8_t)(menu(2, sex) - 1);

    io_puts("\nType a name (up to 15 letters, or just press ENTER):\n> ");
    io_getline(buf, (int)sizeof buf);
    strncpy(game_state.name, buf[0] ? buf : "Stranger", sizeof game_state.name - 1);
    game_state.name[sizeof game_state.name - 1] = '\0';

    io_puts("\nBuilt: "); io_puts(game_state.name); io_puts(" ("); io_puts(sex[game_state.gender]); io_puts(")\n");
    dlg(D_BUILD_REJECT);
}

static void play(void)
{
    static const char *const chars[] = { "Avery  - easier puzzles (Easy)", "Aryu   - harder puzzles (Hard)" };

    memset(&game_state, 0, sizeof game_state);
    game_state.loc = LOC_ROOM;

    character_builder();

    io_cls();
    io_puts("=========== CHARACTER SELECT ===========\n");
    game_state.ch = (Character)(menu(2, chars) - 1);

    io_cls();
    header("CORNER OF BED");
    io_puts(ART_BEDROOM);
    dlg(D_INTRO);
    dlg(D_DEAD_GIRL);
    dlg(D_CANNOT_LEAVE);
    dlg(D_OBJECTIVES);
    io_puts("(Type 'help' at any prompt for commands.)\n");

    try_guess();                                  /* flowchart: asked right after the prologue */

    while (!game_state.won) {
        switch (game_state.loc) {
        case LOC_ROOM:   do_room();   break;
        case LOC_DESK:   do_desk();   break;
        case LOC_CLOSET: do_closet(); break;
        }
    }
    win_screen();
}

void game_start(void)
{
    static const char *const l[] = { "New Game", "How to Play", "Credits", "Quit" };

    for (;;) {
        io_cls();
        io_puts(ART_TITLE);
        dlg(D_TAGLINE);
        io_puts("=========== MAIN MENU ===========\n");
        int c = menu(4, l);
        if (c == 4) {
            io_puts("\nThanks for playing. Press the RESET button on the board to play again.\n");
            hw_halt();
        }
        if (c == 1)      play();
        else if (c == 2) { io_puts("\nHOW TO PLAY: type the number of a choice. Commands: map, recall, inv, help\n"); dlg(D_HOWTO); }
        else             { io_puts("\nCREDITS\n"); dlg(D_CREDITS); }
    }
}
