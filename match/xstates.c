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
