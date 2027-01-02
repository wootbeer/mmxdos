/* Extras that change the game: hooks on a few of its routines. What the cheats give is noted in `given`,
 * and taken back before the game saves or when they're switched off. */
#include "machine.h"
#include "extras.h"
#include <string.h>

#define GAME_LOOP       0x0104BDu
#define GAME_LOOP_END   0x011B65u
#define STAGE_SELECT    0x0134F0u
#define MAVERICK_INTRO  0x0165EEu
#define PICTURE_SHOW    0x029215u
#define TITLE_MENU      0x0292DBu
#define OPENING         0x029DBBu
#define SAVE_SCREEN     0x02BEACu
#define X_FRAMES_LOAD   0x033230u
#define TICKS           0x29F23Cu   /* 120 a second, from each life's start */
#define KEYS            0x09291Cu   /* keys_held: 0x80 fire as it goes down, 0x20 while it's held */
#define KEYS_BOARD      0x09291Fu   /* what it's made of each time: the keyboard's, */
#define KEYS_PAD        0x092920u   /* and the joystick's */
#define X_STATUS        0x2AFEE7u   /* 0x80, then 0xC0, then 0x40: the buster charges */
#define CHARGE_LEVEL    0x29F1BCu
#define WEAPON          0x29F19Cu
#define WEAPON_NEXT     0x0145D1u
#define WAIT_TICKS      0x016E56u
#define PALETTE_FADE_OUT 0x033C55u
#define PLAYER_TYPES    0x082D92u   /* X's routine by what he does: one of them each frame */
#define TYPES 22
#define HOOKS (10 + TYPES)

#define PLAYER          0x2AFE67u
#define HITS            0x2AFE7Cu   /* word */
#define ENERGY_MAX      0x082AD8u
#define LIVES           0x29F1F0u
#define STAGE           0x29F1F4u
#define GAME_FLAGS      0x29F1B8u
#define FADE_TIME       0x29F210u
#define STAGE_LEAVE     0x2AF7A0u   /* word */
#define UPGRADES        0x2AF790u   /* word: helmet, legs, body, arms, the Hadouken */
#define HEARTS          0x29F1D4u
#define TANKS           0x29F1D0u
#define STORES          0x29EC20u
#define STORES_COUNT    0x29F1CCu
#define WEAPON_ENERGY   0x29EBF8u
#define WEAPON_ITEMS    0x085ABFu   /* 16 bytes each, at 8 the stage its weapon is won in */

#define DYING 8                     /* player.type */
#define FALLEN 11
#define LEAVES(type) ((type) == 9 || (type) == 10 || (type) == 14 || (type) == 15)     /* the stage is won */
#define STAGES_DONE 0x29F1C8u
#define ALL_HEARTS 0x1FEu
#define ALL_TANKS  0x0B8u
#define HOOK 0xF1
#define PLAYING 3                   /* player.type: the game reads what's typed only then */
#define SCAN_CODE 0x09291Bu
#define CHEATS 0x083B0Au            /* CODES of them, 5 scan codes and a 0 each */
#define BACKSPACE 0x0E              /* forgets what was typed before */

int extra[EXTRAS];

static uint32_t hooked[HOOKS];
static uint8_t first_byte[HOOKS];
static int hooks, opening_skipped, begin;    /* begin: stage + 1 to start a new game in */
static struct {
    uint32_t upgrades, hearts, tanks;
    int32_t hits;                   /* his energy a frame ago */
    int32_t going, lives;           /* stage + 1 to go to, and the lives to have there */
    int32_t again;                  /* it is the same one: without its Maverick shown first */
    int32_t time;                   /* in the stage, without the pauses */
} given;

static uint32_t get16(uint32_t a) { return M[a] | (uint32_t)M[a + 1] << 8; }
static void set16(uint32_t a, uint32_t v) { M[a] = (uint8_t)v; M[a + 1] = (uint8_t)(v >> 8); }

static void hook(uint32_t address)
{
    int i;

    for (i = 0; i < hooks; i++)
        if (hooked[i] == address)
            return;
    hooked[hooks] = address;
    first_byte[hooks++] = M[address];
    M[address] = HOOK;
}

/* ---------------------------------------------------------------- what the cheats give */

static uint32_t won_in[9];          /* weapon_items, as they come */

/* a weapon that is won in no stage is always there */
static void weapons_set(void)
{
    int i;

    for (i = 1; i < 9; i++)
        set32(WEAPON_ITEMS + 16 * (uint32_t)i + 8, extra[X_WEAPONS] ? 0 : won_in[i]);
}

/* what's had of `all`, with it given or not */
static uint32_t give(uint32_t has, uint32_t all, uint32_t *mine)
{
    uint32_t more = all & ~has;

    if (!all) {
        has &= ~*mine;
        *mine = 0;
    } else if (more)                /* else it has been given, or he has it all */
        *mine = more | (*mine & has & all);
    return has | more;
}

static void armour_set(int on)
{
    uint32_t was = get16(UPGRADES), all = 0, is;
    extern uint32_t rig_stack;

    if (on)
        all = (extra[X_ARMOUR] ? 15 : 0) | (extra[X_HADOUKEN] ? 16 : 0);
    is = given.upgrades & ~all;     /* one of the two may have been switched off */
    was &= ~is;
    given.upgrades &= ~is;
    is = give(was, all, &given.upgrades);
    was = get16(UPGRADES);
    set16(UPGRADES, is);
    if (on && ((was ^ is) & 15)) {  /* he looks another way */
        uint32_t a = is & 15, stack = rig_stack;
        rig_stack = (cpu.r[ESP] & ~3u) - 16;
        asm_call(X_FRAMES_LOAD, 1, &a);
        rig_stack = stack;
    }
}

static void tanks_set(int on)
{
    uint32_t hearts = mem32(HEARTS), tanks = mem32(TANKS), i, n, count = mem32(STORES_COUNT);
    int32_t most = 16;

    on = on && extra[X_TANKS];
    if (!on && !given.hearts && !given.tanks)
        return;
    set32(HEARTS, give(hearts, on ? ALL_HEARTS : 0, &given.hearts));
    set32(TANKS, give(tanks, on ? ALL_TANKS : 0, &given.tanks));
    if (hearts == mem32(HEARTS) && tanks == mem32(TANKS))
        return;
    for (n = i = 0; i < 13; i++) {
        most += mem32(HEARTS) >> i & 1 ? 2 : 0;
        n += mem32(TANKS) >> i & 1;
    }
    n = n > 4 ? 4 : n;
    for (i = count; i < n; i++)
        set32(STORES + 4 * i, 14);              /* full */
    set32(STORES_COUNT, n);
    if ((int16_t)get16(HITS) == (int32_t)mem32(ENERGY_MAX) || (int16_t)get16(HITS) > most)
        set16(HITS, (uint32_t)most);
    set32(ENERGY_MAX, (uint32_t)most);
}

/* ---------------------------------------------------------------- the calls */

static int in_game(void)
{
    uint32_t from = machine_caller();

    return from >= GAME_LOOP && from < GAME_LOOP_END;
}

static struct {
    uint32_t ticks;                 /* the last frame's */
    int32_t since;                  /* frames since a rapid shot */
    int32_t most;                   /* his most energy, a frame ago */
    int32_t helped;                 /* a cheat was on in this stage */
} counts;
static int cleared_time, cleared_stage;

/* The fire key, as X is about to see it. Rapid: held, it goes down again every fourth picture, and doesn't
 * charge. Charging: let go, it's held; pressed, it lets go, and what's charged is fired. */
static void fire_keys(int32_t type)
{
    int held = (M[KEYS_BOARD] | M[KEYS_PAD]) & 0x20, down = M[KEYS] & 0x80, weapon = (int)mem32(WEAPON);

    if (type <= 2 || type == DYING || type == FALLEN || type == 0xA || type == 0xF || type == 0x12 || type == 0x14)
        return;                                 /* he isn't the player's */
    if (extra[X_FIRE] == FIRE_RAPID && weapon != 4) {       /* the Fire Wave goes on as it is */
        counts.since = !held || down ? 0 : counts.since + 1;
        M[KEYS] &= (uint8_t)~0x20;
        if (counts.since == 4) {
            counts.since = 0;
            M[KEYS] |= 0x80;
        }
    } else if (extra[X_FIRE] == FIRE_CHARGES && weapon != 4 && (!weapon || get16(UPGRADES) & 8)) {
        if (down && mem32(CHARGE_LEVEL)) {
            M[KEYS] &= (uint8_t)~0xA0;
            M[KEYS_BOARD] &= 0x7F;
            M[KEYS_PAD] &= 0x7F;
        } else {
            M[KEYS] |= 0x20;
            if (!(M[X_STATUS] & 0xC0))
                M[X_STATUS] |= 0x80;
        }
    }
}

/* What a hit costs, changed after it's been taken off. As they were: a fall on spikes (it takes all he has),
 * and Vile's and the like that leave him 1 for the story. */
static void damage_change(int32_t type)
{
    int32_t hits = (int16_t)get16(HITS), lost = given.hits - hits, stage = (int32_t)mem32(STAGE);

    if (!extra[X_DAMAGE] || extra[X_ENERGY] || lost <= 0 || given.hits <= 0 || type == DYING || type == FALLEN ||
        counts.most != (int32_t)mem32(ENERGY_MAX) || (!hits && lost > 8) || (hits == 1 && (!stage || stage > 8)))
        return;
    hits = extra[X_DAMAGE] == DAMAGE_HALF ? given.hits - (lost + 1) / 2 : extra[X_DAMAGE] == DAMAGE_DOUBLE ? hits - lost : 0;
    set16(HITS, (uint32_t)(hits < 0 ? 0 : hits));
}

static int code_asked, code_typed;  /* code + 1, and how much of it, with the backspace */

/* A letter a frame. The game looks at it after X's turn, this is before */
static void code_type(int32_t type)
{
    if (!code_asked || type != PLAYING)
        return;
    M[SCAN_CODE] = code_typed ? M[CHEATS + 6 * (uint32_t)(code_asked - 1) + (uint32_t)code_typed - 1] : BACKSPACE;
    if (++code_typed == 6) {
        code_asked = 0;
        counts.helped = 1;
    }
}

static uint64_t frame_when;

/* X's routine is about to run: the enemies have had their turn, and he hasn't looked at his energy */
static void frame(void)
{
    int32_t hits, most, type = (int32_t)mem32(PLAYER);
    int i;
    uint32_t passed = mem32(TICKS) - counts.ticks;

    counts.ticks += passed;
    if (passed < 60)                /* not a life's start, a screen between, or another state */
        given.time += (int32_t)passed;
    frame_when = now;
    code_type(type);
    fire_keys(type);
    damage_change(type);
    armour_set(1);
    tanks_set(1);
    hits = (int16_t)get16(HITS);
    for (i = X_ENERGY; i < EXTRAS; i++)
        counts.helped |= extra[i];
    counts.helped |= extra[X_DAMAGE] == DAMAGE_HALF;
    if (extra[X_ENERGY] && type != DYING && type != FALLEN) {
        most = (int32_t)mem32(ENERGY_MAX);
        hits = (int16_t)get16(HITS);
        if (hits <= 0)
            hits = given.hits > 1 ? given.hits : most;
        else if (hits < given.hits && hits != 1)        /* 1: Vile leaves him that, for his scene */
            hits = given.hits;
        hits = hits > most ? most : hits;
        set16(HITS, (uint32_t)hits);
    }
    given.hits = hits;
    counts.most = (int32_t)mem32(ENERGY_MAX);
    if (extra[X_WEAPON_ENERGY])
        for (i = 0; i < 10; i++)
            set32(WEAPON_ENERGY + 4 * (uint32_t)i, 28);
    if (given.going) {              /* out as if the last life was lost: that goes to the stage select */
        if (!given.lives)
            given.lives = (int32_t)mem32(LIVES) > 0 ? (int32_t)mem32(LIVES) : 1;
        set32(LIVES, 1);
        set32(FADE_TIME, 0);
        set16(STAGE_LEAVE, 0);
        set32(GAME_FLAGS, mem32(GAME_FLAGS) & ~0x20u);  /* no weapon from it */
    }
}

static uint64_t named_at;

int naming(int cursor)
{
    if (!extra[X_MENDS] || cursor < 0)
        return 0;
    named_at = now;
    return 1;
}

int naming_now(void) { return extra[X_MENDS] && named_at && now >= named_at && now - named_at < IPS / 4; }

static uint64_t back_asked;

void extras_weapon_back(void) { back_asked = now; }

static int weapon_had(int n)
{
    uint32_t won = mem32(WEAPON_ITEMS + 16 * (uint32_t)n + 8);

    return !won || won & mem32(STAGES_DONE);
}

/* The game looks for the next weapon from the one X has: from another one, it finds the one before his */
static void weapon_back(void)
{
    int has = (int)mem32(WEAPON), n = has;

    if (!back_asked || now < back_asked || now - back_asked > IPS / 4 || has < 0 || has > 8)
        return;
    back_asked = 0;
    do
        n = (n + 8) % 9;
    while (n != has && !weapon_had(n));
    if (n != has)
        set32(WEAPON, (uint32_t)(n - 1));
}

/* back to who called, with a result */
static int leave(uint32_t result)
{
    cpu.r[EAX] = result;
    cpu.ip = mem32(cpu.r[ESP]);
    cpu.r[ESP] += 4;
    return LEFT_IT;
}

static int called(uint32_t address)
{
    int stage;

    switch (address) {
    case GAME_LOOP:                 /* a new game, or a saved one: nothing in it is given */
        memset(&given, 0, sizeof given);
        code_asked = 0;
        if (begin) {                /* a new game goes to the stage select first, and that is told the stage */
            given.going = begin;
            given.lives = 3;
            begin = 0;
        }
        break;
    case TITLE_MENU:
        if (begin)
            return leave(1);        /* start a new game */
        break;
    case PICTURE_SHOW:              /* the three before the title */
        if ((extra[X_SKIP] || begin) && !opening_skipped)
            return leave(0);
        break;
    case OPENING:
        if ((extra[X_SKIP] || begin) && !opening_skipped) {        /* only at the start: the title goes on to it */
            opening_skipped = 1;
            return leave(0);
        }
        opening_skipped = 1;
        break;
    case SAVE_SCREEN:
        armour_set(0);
        tanks_set(0);
        break;
    case WEAPON_NEXT:
        weapon_back();
        break;
    case WAIT_TICKS:                /* a pause: a quarter of it, but the opening's and the ending's are for reading */
        if (extra[X_QUICK] && machine_caller() < PICTURE_SHOW && mem32(cpu.r[ESP] + 4) >= 4)
            set32(cpu.r[ESP] + 4, mem32(cpu.r[ESP] + 4) / 4);
        break;
    case PALETTE_FADE_OUT:
        stage = (int)mem32(STAGE);
        if (in_game() && !given.going && given.time > 0 && ((get16(STAGE_LEAVE) && LEAVES(mem32(PLAYER))) ||
                                                            (stage == 12 && mem32(STAGES_DONE) & 0x1000))) {
            cleared_stage = stage;
            cleared_time = counts.helped ? -1 : given.time;
        }
        /* a stage is over; without `stage_leave` it costs a life */
        if (extra[X_LIVES] && !given.going && in_game() && !get16(STAGE_LEAVE) &&
            (int32_t)mem32(LIVES) < 10)
            set32(LIVES, mem32(LIVES) + 1);
        break;
    case STAGE_SELECT:
        given.time = counts.helped = 0;
        if (given.going) {
            stage = given.going - 1;
            set32(LIVES, (uint32_t)given.lives);
            return leave((uint32_t)stage);
        }
        break;
    case MAVERICK_INTRO:
        if (given.going) {
            given.going = given.lives = 0;
            if (given.again)
                return leave(0);
        }
        break;
    default:
        if (in_game())
            frame();
    }
    return NOT_MINE;
}

int extras_hook(uint32_t address)
{
    int i, what;

    for (i = 0; i < hooks; i++)
        if (hooked[i] == address)
            return (what = called(address)) == LEFT_IT ? what : first_byte[i];
    return NOT_MINE;
}

int extras_cleared(int *stage)
{
    int t = cleared_time;

    cleared_time = 0;
    *stage = cleared_stage;
    return t;
}

int extras_stage(void) { return (int)mem32(STAGE); }

int extras_time(void)
{
    return frame_when && now >= frame_when && now - frame_when < 2 * (uint64_t)IPS ? given.time : -1;
}

/* The Hadouken's keys are read there, and forgotten unless his energy is full */
void extras_timer(int before)
{
    static uint32_t kept;

    if (!extra[X_HADOUKEN])
        return;
    if (before) {
        kept = get16(HITS);
        if ((int16_t)kept > 0)
            set16(HITS, mem32(ENERGY_MAX));
    } else
        set16(HITS, kept);
}

static int stage_played(void)
{
    return hooks && !machine_in_menu() && mem32(PLAYER) < TYPES && (int32_t)mem32(LIVES) > 0;
}

int extras_code(int code)
{
    if (!stage_played())
        return 0;
    code_asked = code + 1;
    code_typed = 0;
    return 1;
}

int extras_code_on(int code)
{
    int bit = code == CODE_HADOUKEN ? 4 : code;

    return bit > 4 || (code == CODE_WIN) ? -1 : (int)(get16(UPGRADES) >> bit & 1);
}

int extras_go(int stage)
{
    if (!stage_played())
        return 0;
    given.again = stage < 0;
    given.going = (stage < 0 ? (int)mem32(STAGE) : stage) + 1;
    return 1;
}

void extras_begin(int stage) { begin = stage + 1; }

void extras_changed(void)
{
    if (hooks)
        weapons_set();
}

void extras_start(void)
{
    uint32_t i;

    for (i = 1; i < 9; i++)
        won_in[i] = mem32(WEAPON_ITEMS + 16 * i + 8);
    hook(GAME_LOOP);
    hook(STAGE_SELECT);
    hook(MAVERICK_INTRO);
    hook(PICTURE_SHOW);
    hook(TITLE_MENU);
    hook(OPENING);
    hook(SAVE_SCREEN);
    hook(WAIT_TICKS);
    hook(PALETTE_FADE_OUT);
    hook(WEAPON_NEXT);
    for (i = 0; i < TYPES; i++)
        hook(mem32(PLAYER_TYPES + 4 * i));
    extras_changed();
}

void extras_state(state_part *part, int loading)
{
    part(&given, sizeof given);
    part(&counts, sizeof counts);
    if (loading) {
        opening_skipped = 1;
        code_asked = 0;
        extras_changed();
    }
}
