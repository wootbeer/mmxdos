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
