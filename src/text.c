#include <stddef.h>
#include "text.h"

/* ===========================================================================
 * This is where all of the dialogue is!
 *
 * Tips: use \n for a new line; write a quote mark inside text as \" ; long text can be
 * split into several quoted pieces, one after another, before the comma. Always end each
 * slot with a comma. A slot left as "" prints nothing.
 * ========================================================================= */
static const char *const DLG[D_COUNT] = {
/* ---- title / menus ---- */
[D_TAGLINE]       = "whO",   /* shown under the title art */
[D_HOWTO]         = "You are a ghost. There is a girl. She has passed, and you must find out the reason why.",   /* How to Play screen */
[D_CREDITS]       = "Written in C and ARM assembly for the STM32 NUCLEO-L476RG."
                    "\nThank you for playing.",   /* Credits screen */
/* ---- character builder ---- */
[D_BUILD_REJECT]  = "We appreciate your feedback. however, it seems like your past life is still unfinished. "
                    "We cannot let you continue anew until you find the reason of your past life's end. "
                    "Until you solve the reason behind your old death, we cannot allow you to reborn.",
/* ---- prologue ---- */
[D_INTRO]         = "You awake from being shunned onto the planet. It's dark.\n You can't fully make out your surroundings yet.",   /* Corner of Bed */
[D_DEAD_GIRL]     = "You notice someone on the edge of a bed. It's a girl. She seems no older than 14 years old, \n"
                    "and both her arms and legs are stiff. Trying to make out her face in the dark is almost impossible."
                    "\n You faintly notice her shirt. It's a shirt for a band you can't recognize. It's incredibly oversized on her body.",   /* the girl on the floor */
[D_CANNOT_LEAVE]  = "You cannot move on, until you realize why.",   /* you cannot leave this world peacefully... */
[D_OBJECTIVES]    = "If you must figure this out, you'll have to understand the person she was. Maybe there are clues about herself "
                    "\naround the room. There shouldn't be more than a few things.",   /* things you must learn about the girl */
[D_READY_Q]       = "Do you believe you know who she is?",   /* are you ready to guess who she is? */
[D_HURRY]         = "Then what are you doing here?",   /* answered No */
[D_NOT_READY]     = "You are not yet prepared. Go.",   /* then you aren't ready... (after wrong answers) */
/* ---- rooms ---- */
[D_ROOM]          = "You stand in the middle of the room. You notice a slight sliver of light"
                    "\ndrift from the bedroom door. There's also a desk, a slightly opened closet, and a small TV. There"
                    "\nlooks to be something resembling a laptop on the desk, and it seems to have a drawer underneath.",   /* middle of the room */
[D_DESK]          = "The desk is almost depressing. While there seems to only be a few necessities for doing work, you notice"
                    "\nthat everything is organized. There's a stand for her pens and pencils, and sticky notes surrounding the"
                    "\nperimeter. They're all in the same color."
                    "\nWhat is written on them seems to be either nonsensical or random numbers. You see no importance in them.",   /* explanation of surroundings at the desk */
[D_CLOSET]        = "You peek into the closet. To call it a mess would be an understatement. Barely hung up shirts, random assortments"
                    "\nof clothing sit on the floor and cords for what can only be guessed were made for consoles or electronics."
                    "\nHowever, looking closely at the pile of clothes, you notice something glistening.",   /* entering the closet */
[D_CLOSET_LOCKED] = "You turn away from the closet, you've seen all that you need to.",   /* closet can no longer be opened */
/* ---- drawer / lock pick / diary ---- */
[D_DRAWER_LOCKED] = "Ignoring the possibility of the logistics of opening a physical drawer as a ghost, you attempt to anyway."
                    "\nDespite what you believed, pulling on it shows that it's locked shut. A 4 key lock is what stands between you and"
                    "\nwhat's inside.",   /* the drawer is locked */
[D_LOCK_INTRO]    = "LOCK PUZZLE",   /* lock pick puzzle starts */
[D_LOCK_PIN]      = "CLICK!",   /* shown when a pin clicks into place */
[D_LOCK_OK]       = "The lock snaps open with a visible click sound. Sweet! The drawer begins to slide open.",   /* lock opened */
[D_LOCK_FAIL]     = "It seems the code didn't work... You'll have to try again.",   /* pick snapped / lock reset */
[D_DRAWER]        = "The drawer slides open. Inside is an assortment of toys, some pencils, a drawing pad, and a diary."
                    "\nMost of it looks like it hasn't been touched in years. The diary, though, has been handled so much that its edges are worn soft.",   /* drawer opens: toys, pencils, drawing pad and a diary */
[D_DIARY_1]       = "You open the diary. The topics are sporatic, jumping from her favorite snack of the day,"
                    "\ninto what seems to be a fictional character and how 'uninteresting they are to anyone with a brain'. You see that"
                    "\nshe was very opinionated. As you continue, you notice a name continously pop up more and more. The name was Ellie."
                    "\nThey talk about how beautiful they looked, how interesting they seemed from afar. What they wished they would do together,"
                    "\nwhat shows the writer believed they would love. It starts off loving, but each page almost gets more illegible.",   /* first page */
[D_DIARY_2]       = "The writing gets sporadic, you notice that each paragraph now begins with '12/24'. The cute drawings become more"
                    "\nlike what you'd see in a horror movie. Then, it stops. An empty few pages follow the insane trail, until you see it.",   /* writing becomes sporadic, 12/24 many times  (CODE clue) */
[D_DIARY_3]       = "It's a love letter. It's like all of her thoughts were controlled and put to rest to make sure that this was legible for"
                    "\nthe girl she talked about.",   /* empty pages, a love letter                 */
[D_DIARY_4]       = "The last sentence reads, 'I hope that we can at least become friends, as you matter more to me than anything else."
                    "\nBest wishes, Avery.",   /* last page: "Best wishes, Avery"            (NAME clue) */
/* ---- laptop ---- */
[D_LAPTOP]        = "You walk to the laptop ontop the desk. It lays flat, unopened and with the charger still plugged in."
                    "\nThe top is decorated with characters, stickers, and what can be inferred as artist logos. Seems like she"
                    "\nhad a real interest in music. You open the laptop, and it pops into the lock screen.",   /* a laptop sits on the desk */
[D_LAPTOP_LOCKED] = "It seems to be locked. You notice that it only accepts 4 numbers, so it might be a 4-digit code.",   /* it's locked by a 4 numbered passcode */
[D_PASS_HINT]     = "You read the hint at the bottom. It says 'my lover's day",   /* hint: my lover's day */
[D_PASS_FAIL]     = "You spam the keyboard hoping something happens. You read 'password denied!' and realize that you should"
                    "\nprobably try something else.",   /* wrong code / random buttons */
[D_PASS_OK]       = "You type in the code knowingly.",   /* puts in the numbers knowingly */
[D_LAPTOP_LEAVE]  = "Aryu beckons at you from across the room. Whatever is on that laptop can wait.",   /* beckons you away / leaving the laptop */
[D_TIMING_INTRO]  = "You tap the camera app. Instead of opening, it asks you to prove it's really you. A small bar slides back and forth across the screen,"
                    "\nand the app will only open if you stop it inside the marked zone.",   /* timing puzzle starts (the camera app is locked) */
[D_TIMING_HIT]    = "The bar flashes green.",   /* after a good click */
[D_TIMING_MISS]   = "The bar flashes red. Too early, or too late.",   /* after a bad click */
[D_TIMING_OK]     = "The bar fades away, and the camera app finally opens.",   /* timing puzzle solved */
[D_TIMING_FAIL]   = "The app locks you out. Not that surprising, considering you're a ghost with no real hands. You can try again whenever you're ready.",   /* timing puzzle failed (Hard) */
[D_CAMERA]        = "The camera app isn't a camera at all. It's an online gps, and there's a dot on the map that's moving, slowly, like someone walking home."
                    "\nThe dot has a name attached to it: 'Ellie'. It's the same name that filled the diary.",   /* camera app = online gps ... Ellie  (ELLIE clue) */
[D_SOCIAL]        = "You open the social media page. It's a profile for a girl. There are posts of her with some other girl, both of them smiling."
                    "\nFor some reason, you blur her face.",   /* social media profile (no clue) */
[D_BJ_INTRO]      = "BLACKJACK TIME!!!!!",   /* OPTIONAL Blackjack starts (no clue) */
[D_BJ_WIN]        = "You beat the dealer! You win!",   /* you beat the dealer */
[D_BJ_LEAVE]      = "You exit the game. You are now back onto the home screen.",   /* you left the table */
/* ---- closet ---- */
[D_ITEM_UNIFORM]  = "Underneath the pile, you find a school uniform. It's the only thing in the closet that has been folded, and it's hardly worn."
                    "\nSo she was a student.",   /* school uniform  (STUDENT clue) */
[D_ITEM_KNIFE]    = "That glistening was a pocket knife, standing prominently on top of a pile of bundled clothes. It's almost like it was put there on purpose."
                    "\nYou decide not to think about why.",   /* pocket knife */
[D_ITEM_TEES]     = "The rest of the pile is rock band tees. Every one of them is a band you can't recognize, and every one of them is far too big for her.",   /* rock band tees */
[D_BAG_SPOT]      = "Wait. There's something on top of the shelf. It's a bag. What is that?",   /* something on the shelf: a bag */
[D_FAIR]          = "Fair. Some things are better left alone.",   /* left the bag alone */
[D_BAG_1]         = "You open the bag, and regret it immediately. It looks like what a serial killer would keep in their room."
                    "\nStrands of hair(?), and polaroid photos of the same girl, over and over and over.",   /* inside the bag */
[D_BAG_2]         = "There's a heart drawn all over the bag in red sharpie, traced so many times that the fabric has started to fray.",   /* heart drawn in red sharpie */
[D_BAG_3]         = "This is beyond reasonable. You don't need to see any more.",   /* reaction */
[D_BAG_LOCKED]    = "You shut the door. As far as you're concerned, you saw a school uniform, and nothing else."
                    "\nThe closet won't open again.",   /* you shut the door, the closet is now locked */
/* ---- final questions ---- */
[D_Q1]            = "Alright. Then tell me. What was her name?",   /* what was her name? */
[D_Q1_OK]         = "Sounds right to me. Keep going.",
[D_Q2]            = "Good. Now, who was she?",   /* who was she? */
[D_Q2_OK]         = "Yeah. That makes the most sense.",
[D_Q3]            = "Then tell me why. Why did she end her life? Why did she end her life? Why did she end her life, ###r#?",   /* why did she kill herself? (any answer works) */
[D_Q3_REPLY]      = "No, no, no. You know exactly why. The name. Her favorite person.",
[D_Q4]            = "What was that girl's name? Tell me.",   /* what was that girl's name? */
[D_Q4_OK]         = "Exactly. Now, tell me.",
[D_REVEAL]        = "Why have you been pretending this whole time? Have you forgotten?",
[D_YOU]           = "It's you.",   /* it's you */
[D_EPILOGUE]      = "It all comes back at once."
                    "\nThe oversized band shirts. The stickers on the laptop. The diary, and the name that filled it. The love letter that was never sent."
                    "\nYou were the girl on the bed. Avery. A student who loved someone quietly, so quietly that no one, not even the person she loved, ever knew."
                    "\nShe wrote that she was sorry to her parents, sorry she couldn't be the way they wanted her to be. She believed that being herself was the thing that needed forgiving."
                    "\nIt wasn't. Nothing about who she was needed forgiving. She just didn't have anyone to tell, and the silence grew louder than everything else."
                    "\nYou needed to know. Not to change what happened, but to finally stop carrying it.",
/* ---- win screen ---- */
[D_WIN]           = "You remember now, and you can finally let go. The room fades, quiet and warm, and for the first time in a long time, nothing is unfinished."
                    "\n"
                    "\nThank you for playing."
                    "\n"
                    "\nIf this story felt close to home, you're not alone. In the U.S., you can call or text 988 at any time to talk with someone.",
};

const char *dialogue_text(DlgId id)
{
    if ((int)id < 0 || id >= D_COUNT || DLG[id] == NULL) return "";
    return DLG[id];
}

/* RECALL sentences. Order: name, student, Ellie, code. */
const char *const CLUE_TXT[4] = {
    "The dead girls name is Avery.",
    "The dead girl was a student at some school.",
    "The girl she liked was named Ellie",
    "The code is 1224.",
};
