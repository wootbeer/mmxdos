/* X's states other than play, one routine each, by player.type through player_types (082D92):
 * the beam in at a stage's start, dying, walking by himself, and the rest. Matching the original
 * byte for byte. */
#include "mmx.h"

extern void anim_run(char *script, struct object *obj);
extern unsigned short anim_cmd;         /* what anim_run leaves: the command */
extern short anim_args[3];              /* and its arguments */
extern struct frame *anim_frame;        /* the frame it chose */
extern int sprite_list_3(int camera_x, int camera_y, struct object *obj, struct frame *frame);

/* the beam: its script's object, then the parts it draws, each with its own script */
extern struct object beam;
extern struct object beam_parts[5];
extern int dword_2B080E;
extern char beam_script[];
extern char beam_part_scripts[][0xB4];

/* X beaming in at a stage's start (types 0 and 1): the beam's script places its parts; at its
 * end (command 3) X lands, type 2.
 * NOT YET MATCHING by one register: the first loop counts in eax in the original, in ebx here
 * (and so two bytes longer). */
void player_beam_in(void)
{
    unsigned short cmd;
    int i;
    int parts;
    int j;

    if (player.type == 0) {
        dword_2B080E = 0;
        beam.anim_step = 0;
        for (j = 0; j < 5; j++)
            beam_parts[j].anim_step = 0;
        player.type = 1;
    }
    anim_run(beam_script, &beam);
    cmd = anim_cmd;
    parts = anim_args[0];
    for (i = 0; i < parts; i++) {
        anim_run(beam_part_scripts[i], &beam_parts[i]);
        if (anim_cmd == (unsigned short)2) {
            beam_parts[i].x = anim_args[0] + camera_x;
            beam_parts[i].y = anim_args[1] + camera_y;
            object_set_frame(&beam_parts[i], anim_frame);
        }
    }
    switch (cmd) {
    case 1:
        for (i = 0; i < parts; i++)
            sprite_list_3(camera_x, camera_y, &beam_parts[i], beam_parts[i].frame);
        break;
    case 3:
        player.type = 2;
        sound_play(0x1C);
        break;
    }
}

extern int probe_w, probe_dx, probe_h, probe_dy;
extern int layer_render(struct object *obj, int layer, int flags);
extern void camera_update(int push_y);
extern int sprite_single(int camera_x, int camera_y, struct object *obj, struct frame *frame);
extern int beam_floor;                  /* how far down the beam brings X */
extern unsigned short land_hit;         /* what X hit landing from a drop */

/* X landing from the beam (type 2): down 16 pixels a frame to the floor (a splash if he lands
 * in water), then his landing frames; 1 when done, and on to type 3 (play).
 * NOT YET MATCHING: the original keeps done's 0 in ebx for player.steps = 0 at the end and pushes
 * a plain 0 to layer_render; Watcom here does the reverse (and adds ebx's 1 to player.type). */
int player_beam_land(void)
{
    int done;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    done = 0;
    if (player.steps == (short)0) {
        push_y = 16;
        if (player.bottom + 16 >= beam_floor) {
            if (layer_render(&player, 1, 0) & 4) {
                sound_play(0x17);
                player.steps++;
            }
            player.y += push_y;
            camera_update(push_y);
        } else
            player.y += 16;
        object_set_frame(&player, &x_frames[138]);
        if (!map_attr_at(player.x, player.bottom - 17, 1).b.water
            && map_attr_at(player.x, player.bottom - 1, 1).b.water) {
            spawner.x = player.x;
            spawner.y = (player.bottom - 1) & ~0xF;
            spawner.facing.all = 0;
            object_spawn(&spawner, 0x4C);
        }
    } else if (player.steps < (short)2)
        object_set_frame(&player, &x_frames[player.steps++ + 138]);
    else if (player.steps <= (short)4)
        object_set_frame(&player, &x_frames[player.steps++ + 80]);
    else {
        player.steps = 0;
        done = 1;
        player.type++;
    }
    sprite_single(camera_x, camera_y, &player, player.frame);
    return done;
}

/* X dropped in, out of control until he lands (type 5) */
void player_drop(void)
{
    int hit;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    land_hit = hit = layer_render(&player, 1, 3);
    player.x += push_x;
    player.y += push_y;
    if (hit & 4) {
        player.status.all = 0;
        player.steps = 0;
        object_set_frame(&player, &x_frames[76]);
    } else
        object_set_frame(&player, &x_frames[73]);
    sprite_single(camera_x, camera_y, &player, player.frame);
}

/* X standing, facing right, with no control (type 4) */
void player_stand(void)
{
    player.facing.all = 0;
    object_set_frame(&player, &x_frames[0]);
    sprite_single(camera_x, camera_y, &player, player.frame);
}

/* X held in frame 81 (type 6) */
void player_pose(void)
{
    object_set_frame(&player, &x_frames[81]);
    sprite_single(camera_x, camera_y, &player, player.frame);
}

extern void anim_goto(char *script, struct object *obj, int label);
extern int dialog_run(int speaker, unsigned short page);
extern char talk_script[], leave_script[], upgrade_script[], win_script[];

/* X in a scene, dropping in and talking (type 7), by a script: 1 a frame with his knees bent,
 * 3 falling till he lands, 4 the dialog box (its result: 0x4000 X's mouth in the low bits,
 * 0x8000 it's over), 5 done. */
void player_talk(void)
{
    int hit;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    anim_run(talk_script, &player);
    switch (anim_cmd) {
    case 3:
        hit = layer_render(&player, 1, 3);
        player.x += push_x;
        player.y += push_y;
        player.facing.all = 0;
        object_set_frame(&player, anim_frame);
        if (hit & 4) {
            anim_goto(talk_script, &player, 0x8001);
            sound_play(0x17);
        }
        break;
    case 1:
        object_set_frame(&player, &x_frames[76]);
        break;
    case 2:
        break;
    case 4:
        hit = dialog_run(anim_args[0], anim_args[1]);
        if (hit & 0x4000)
            object_set_frame(&player, &x_frames[(hit & 0x3FFF) + 76]);
        if (hit & 0x8000)
            player.anim_step++;
        break;
    case 5:
        player.state |= 2;
        break;
    }
    sprite_single(camera_x, camera_y, &player, player.frame);
}

extern short camera_free;               /* 0 while a fight holds the camera */
extern unsigned char script_keys, script_keys2;     /* the keys while X walks by himself */
extern short stage_leave;               /* X has gone: the stage ends */
extern void player_update(void);

/* X leaving after a boss (types 9 and 0xA): he walks to the middle of the screen, then beams up
 * and out. */
int player_beam_out(void)
{
    if (player.type == 9) {
        player.type = 10;
        player.anim_step = 0;
        camera_free = 0;
    }
    anim_run(leave_script, &player);
    switch (anim_cmd) {
    case 1:
        if (AS_INT(player.status) & 0x1F) {
            script_keys = 0;
            script_keys2 = 0;
            player_update();
        } else if (camera_x + 152 > player.x) {
            script_keys = 1;
            script_keys2 = 0;
            player_update();
        } else if (camera_x + 168 < player.x) {
            script_keys = 2;
            script_keys2 = 0;
            player_update();
        } else {
            player.anim_step++;
            sound_play(0x1D);
        }
        break;
    case 2:
        player.facing.all = 0;
        player.y -= 16;
        if (player.y < camera_y)
            player.anim_step++;
        break;
    case 4:
        stage_leave = 1;
        break;
    }
    if (sprite_single_set <= 0)
        sprite_single(camera_x, camera_y, &player, player.frame);
    return 0;
}

extern int fade_time;                   /* frames left till the screen fades out */
extern short fading;

/* X gone (type 0xB): the wait, then the fade */
void player_gone(void)
{
    if (fade_time > 0)
        fade_time--;
    if (fade_time < 16)
        fading = 1;
}

/* X getting a part of the armour (type 0xC): he drops to the capsule's floor, and his frame is
 * the one with the parts he has */
void player_upgrade(void)
{
    int hit;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    anim_run(upgrade_script, &player);
    switch (anim_cmd) {
    case 1:
        if (player.flags.landed) {
            object_set_frame(&player, &x_frames[(*(unsigned short *)&upgrades & 0xF) + 143]);
            player.anim_step++;
        } else {
            push_y = 2;
            hit = layer_render(&player, 1, 3);
            player.x += push_x;
            player.y += push_y;
            if (hit & 4) {
                player.flags.landed = 1;
                object_set_frame(&player, &x_frames[(*(unsigned short *)&upgrades & 0xF) + 143]);
                player.anim_step++;
            } else
                object_set_frame(&player, &x_frames[32]);
        }
        break;
    case 2:
        object_set_frame(&player, player.frame);
        break;
    }
    sprite_single(camera_x, camera_y, &player, player.frame);
}

extern int sine[91];                    /* sin(degrees) * 256 */

int cos_deg(int a)
{
    while (a < 0)
        a += 360;
    while (a >= 360)
        a -= 360;
    if (a <= 90)
        return sine[90 - a];
    if (a <= 180)
        return -sine[a - 90];
    if (a <= 270)
        return -sine[270 - a];
    return sine[a - 270];
}

int sin_deg(int a)
{
    while (a < 0)
        a += 360;
    while (a >= 360)
        a -= 360;
    if (a <= 90)
        return sine[a];
    if (a <= 180)
        return sine[abs(a - 180)];
    if (a <= 270)
        return -sine[a - 180];
    return -sine[abs(a - 360)];
}

extern short dying;
extern int rings;                       /* how many rings of the burst are out */
extern short ring_2, ring_3;            /* the second and the third have started */
extern struct object burst[10][3];      /* the balls of X's burst: by angle, by ring; the ball's
                                           angle in timer, its distance in steps */

/* X's death (type 8): 20 frames of him breaking up, then rings of 10 balls going out, turning,
 * the next one started as each gets 50 pixels away; and the fade when the time is up.
 * NOT YET MATCHING: the same instructions, but esi and edi are the other way round in the second
 * loops (and ebx and edi in the first). */
void player_die(void)
{
    int i, x, j, angle, n, r, k, dy, y, dx;

    if (!dying) {
        rings = 1;
        ring_2 = 0;
        ring_3 = 0;
        player.timer = 0;
        player.steps = 0;
        object_set_frame(&player, &x_frames[72]);
        dying = 1;
        for (i = 0; i < 10; i++)
            for (j = 0; j < 3; j++) {
                burst[i][j].steps = 0;
                burst[i][j].timer = 0;
            }
        sound_play(0x1B);
    } else if (player.steps == (short)0) {
        if (player.timer >= (short)0 && player.timer <= (short)4) {
            object_set_frame(&player, &x_frames[72]);
            player.timer++;
        } else if (player.timer >= (short)5 && player.timer <= (short)9) {
            object_set_frame(&player, &x_frames[73]);
            player.timer++;
        } else if (player.timer >= (short)10 && player.timer <= (short)14) {
            sprite_list_extra(camera_x, camera_y, &player, &x_frames[108]);
            player.timer++;
        } else if (player.timer >= (short)15 && player.timer <= (short)19) {
            sprite_list_extra(camera_x, camera_y, &player, &x_frames[109]);
            player.timer++;
        } else
            player.steps++;
    } else if (player.steps == (short)1) {
        x = player.x;
        y = player.y;
        if (ring_2 && !ring_3)
            rings = 2;
        else if (ring_2 && ring_3)
            rings = 3;
        for (k = 0; k < rings; k++)
            for (n = 0; n < 10; n++) {
                angle = burst[n][k].timer + n * 36;
                r = burst[n][k].steps;
                if (burst[n][k].steps < (short)50)
                    burst[n][k].steps += 10;
                else if (burst[n][k].steps < (short)140) {
                    burst[n][k].steps += 5;
                    if (burst[n][k].aim_x < 5)
                        burst[n][k].aim_x++;
                    if (!ring_2)
                        ring_2 = 1;
                    else if (!ring_3)
                        ring_3 = 1;
                } else if (burst[n][k].steps < (short)150)
                    burst[n][k].steps++;
                else {
                    burst[n][k].steps = 0;
                    burst[n][k].aim_x = 0;
                }
                burst[n][k].timer += 3;
                dx = cos_deg(angle) * r / 256;
                dy = sin_deg(angle) * r / 256;
                burst[n][k].x = x + dx;
                burst[n][k].y = y + dy;
                object_set_frame(&burst[n][k], &x_frames[burst[n][k].aim_x + 110]);
                sprite_list_1(camera_x, camera_y, &burst[n][k], burst[n][k].frame);
            }
    }
    camera_update(0);
    sprite_single_set = 0;
    if (!(AS_INT(player.state) & 0x10))
        sprite_single(camera_x, camera_y, &player, player.frame);
    if (fade_time > 0)
        fade_time--;
    if (fade_time < 16)
        fading = 1;
}

extern int sprite_list_0(int camera_x, int camera_y, struct object *obj, struct frame *frame);

/* X only drawn, behind the rest if flag 15 says so (type 0xD) */
void player_show(void)
{
    if (!player.flags.f15)
        sprite_single(camera_x, camera_y, &player, player.frame);
    else {
        sprite_list_0(camera_x, camera_y, &player, player.frame);
        sprite_single_set = 0;
    }
}

extern short camera_sliding;            /* set while the camera slides through a door */

/* X going through a boss door (type 0x13): his walk while the camera slides, then he drops to
 * the floor and stands.
 * NOT YET MATCHING by one register: the walk's frame is worked out in edx in the original, in
 * eax here. */
void player_door(void)
{
    int hit;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 1;
    if (camera_sliding) {
        if (!(AS_INT(player.status) & 0x503F)) {
            player.timer++;
            if (player.timer > (short)19)
                player.timer = 0;
            if (player.timer < (short)0)
                player.timer = 0;
            object_set_frame(&player, &x_frames[8 + (player.timer >> 1)]);
        } else
            object_set_frame(&player, player.frame);
    } else {
        hit = layer_render(&player, 1, 3);
        player.x += push_x;
        player.y += push_y;
        if (hit & 4) {
            object_set_frame(&player, &x_frames[0]);
            player.status.all &= 0xC0;
        } else
            object_set_frame(&player, &x_frames[32]);
    }
    sprite_single(camera_x, camera_y, &player, player.frame);
}

extern void win_sound_load(void);       /* MMX39.RAW in place of the stage's sounds */
extern void music_play(int song, int loops);
extern short music_ended(void);
extern int game_flags;

/* X's win over a boss with the fanfare (types 0xE and 0xF): to the middle of the screen, the
 * song, his pose with the flash, and up and out; game_flags' 0x20 says a stage was beaten */
void player_win(void)
{
    if (player.type == 14) {
        player.type = 15;
        player.anim_step = 0;
        camera_free = 0;
        win_sound_load();
        music_play(4, 1);
    }
    anim_run(win_script, &player);
    switch (anim_cmd) {
    case 1:
        if (AS_INT(player.status) & 0x1F) {
            script_keys = 0;
            script_keys2 = 0;
            player_update();
        } else if (camera_x + 152 > player.x) {
            script_keys = 1;
            script_keys2 = 0;
            player_update();
        } else if (camera_x + 168 < player.x) {
            script_keys = 2;
            script_keys2 = 0;
            player_update();
        } else {
            player.steps = 0;
            player.anim_step++;
        }
        break;
    case 16:
        if (music_ended()) {
            object_set_frame(&player, &x_frames[80]);
            player.steps++;
            if (player.steps > (short)40) {
                player.anim_step++;
                sound_play(0x1D);
            } else if (player.steps == (short)4)
                object_spawn(&spawner, 0x52);
        }
        break;
    case 2:
        player.facing.all = 0;
        player.y -= 16;
        if (player.y < camera_y)
            player.anim_step++;
        break;
    case 4:
        stage_leave = 1;
        if (stage > 0 && stage < 9)
            game_flags |= 0x20;
        break;
    }
    if (sprite_single_set <= 0)
        sprite_single(camera_x, camera_y, &player, player.frame);
}

extern struct object ice;               /* the ice round X: hits to break it, its time in steps */
extern int ice_set;                     /* its first frame (in stage_frames) */
extern unsigned char last_key, byte_09291F, byte_092920;
extern void player_hurt(void);
extern int sprite_list_2(int camera_x, int camera_y, struct object *obj, struct frame *frame);

/* X frozen (types 0x10 and 0x11): 160 frames, fewer for each key pressed; hurt breaks it */
void player_frozen(void)
{
    struct object m;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    if (player.type == 16) {
        ice.hits = 12;
        ice.steps = 160;
        player.type = 17;
    }
    if (ice.hits > (short)0) {
        layer_render(&player, 1, 3);
        player.x += push_x;
        player.y += push_y;
        object_set_frame(&player, &x_frames[0]);
        ice.x = player.x;
        ice.y = player.y;
        ice.facing = player.facing;
        object_set_frame(&ice, &stage_frames[ice_set + 23]);
        sprite_list_2(camera_x, camera_y, &ice, ice.frame);
        sprite_single(camera_x, camera_y, &player, player.frame);
        if (ice.steps-- == (short)0)
            ice.hits = 0;
        if (AS_INT(last_key) & 0x83) {
            if (AS_INT(last_key) & 0x80) {
                last_key &= ~0x80;
                byte_09291F &= ~0x80;
                byte_092920 &= ~0x80;
            }
            ice.hits--;
        }
        if (player.flags.hurt) {
            player.state &= 0x80;
            player.facing.all ^= player.state;
            player_hurt();
            ice.hits = 0;
        }
    } else {
        player.type = 3;
        player.steps = 0;
        m.x = player.x;
        m.y = player.y;
        m.facing.all = 0;
        m.frame = &stage_frames[ice_set + 28];
        m.aim_x = -8;
        m.aim_y = -4;
        object_spawn(&m, 1);
        m.aim_x = 8;
        m.aim_y = -4;
        object_spawn(&m, 1);
        m.aim_x = -4;
        m.aim_y = 0;
        object_spawn(&m, 1);
        m.aim_x = 4;
        m.aim_y = 0;
        object_spawn(&m, 1);
    }
}

extern short hurt_time;

/* X knocked down (type 0x16): 64 frames, or until he's hurt, then back to play */
void player_stunned(void)
{
    int hit;

    probe_w = 6;
    probe_dx = -16;
    probe_h = 3;
    probe_dy = -3;
    push_x = 0;
    push_y = 0;
    land_hit = hit = layer_render(&player, 1, 3);
    player.x += push_x;
    player.y += push_y;
    if (hit & 4) {
        player.status.all = 0;
        player.steps = 0;
        object_set_frame(&player, &x_frames[76]);
    } else
        object_set_frame(&player, &x_frames[73]);
    if (player.flags.hurt || ++player.timer > (short)63) {
        player.state |= 1;
        player.type = 3;
        player.anim_step = 0;
        hurt_time = 0;
        player.steps = 0;
        player.timer = 0;
    }
    sprite_single(camera_x, camera_y, &player, player.frame);
}
