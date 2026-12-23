/* Sound: routines that match the original byte for byte (tools/wmatch.py). */
#include "mmx.h"

/* Nothing loaded, no drivers. */
void sound_tables_clear(void)
{
    long i;

    sound_started = 0;
    digital_driver = 0;
    midi_driver = 0;
    sound_effects_on = 0;
    for (i = 0; i < 0x90; i++) {
        sound_table[i].start = 0;
        sound_table[i].len = 0;
    }
    for (i = 0; i < 8; i++) {
        song_table[i].start = 0;
        song_table[i].len = 0;
    }
}

/* AIL started (the first time) and the drivers installed again from the INI files: up to 8
 * samples for the effects, a sequence for the music. Without a driver, its sound is off. */
void sound_init(void)
{
    long i;

    if (!sound_started) {
        AIL_startup();
        AIL_set_preference(1, 11025);
        AIL_set_preference(2, 0);
        AIL_set_preference(4, 8);
        AIL_set_preference(7, 0);
        AIL_set_preference(8, 0);
        AIL_set_preference(9, 0);
        AIL_set_preference(11, 1);
        AIL_set_preference(10, 120);
        AIL_set_preference(12, 127);
        AIL_set_preference(16, 1);
        timer_start();
        sound_started = 1;
    } else {
        if (midi_driver)
            AIL_uninstall_MDI_driver(midi_driver);
        if (digital_driver)
            AIL_uninstall_DIG_driver(digital_driver);
        midi_driver = 0;
        digital_driver = 0;
    }
    digital_driver = AIL_install_DIG_INI();
    if (digital_driver) {
        /* the bound as an unsigned size: the compiler then tests it before the first pass */
        for (i = 0; i < sizeof sample_handles / sizeof sample_handles[0]; i++) {
            sample_handles[i] = AIL_allocate_sample_handle(digital_driver);
            if (!sample_handles[i])
                break;
        }
        sample_count = i;
    } else {
        sound_flags &= ~0x18;
        sound_flags |= 0x10;
        sample_count = 0;
    }
    midi_driver = AIL_install_MDI_INI();
    if (midi_driver) {
        music_sequence = AIL_allocate_sequence_handle(midi_driver);
    } else {
        sound_flags &= ~6;
        sound_flags |= 4;
    }
}

/* The song stopped and AIL shut down, if it was started. */
void sound_shutdown(void)
{
    if (sound_started) {
        sound_effects_on = 0;
        if (AIL_sequence_status(music_sequence) != SEQ_DONE)
            AIL_end_sequence(music_sequence);
        AIL_shutdown();
    }
}

/* RAW\name into buf as sound id, at most max bytes; returns where the next one goes. A file
 * missing or too big: text mode, a message, exit. */
char *sound_load(char *name, int id, char *buf, int max)
{
    char path[20];
    long size;

    strcpy(path, "RAW\\");
    strcat(path, name);
    sound_file = fopen(path, "rb");
    if (!sound_file) {
        set_text_mode();
        puts(path);
        wait_key_or_time();
        game_exit(-1);
    }
    fseek(sound_file, 0, SEEK_END);
    size = ftell(sound_file);
    fseek(sound_file, 0, SEEK_SET);
    if (size > max) {
        fclose(sound_file);
        set_text_mode();
        printf("effect buffer overflow: %s\n", name);
        wait_key_or_time();
        game_exit(-1);
    } else {
        fread(buf, 1, size, sound_file);
        fclose(sound_file);
        sound_table[id].start = buf;
        sound_table[id].len = size;
    }
    return buf + size;
}

/* Plays a sound on a sample not in use: 11025 Hz, volume 100. Returns the sample, or
 * sample_count if none is free; 8 while sound effects are off. */
int sound_play(int id)
{
    long i;

    if (sound_flags & 0x10)
        return 8;
    for (i = 0; i < sample_count; i++)
        if (AIL_sample_status(sample_handles[i]) == SMP_DONE)
            break;
    if (i < sample_count && id < 0x90 && sound_table[id].start) {
        AIL_init_sample(sample_handles[i]);
        AIL_set_sample_type(sample_handles[i], 0, 0);
        AIL_set_sample_address(sample_handles[i], sound_table[id].start, sound_table[id].len);
        AIL_set_sample_playback_rate(sample_handles[i], 11025);
        AIL_set_sample_volume(sample_handles[i], 100);
        AIL_start_sample(sample_handles[i]);
    }
    return i;
}

/* Plays a sound and has fn called when it ends; returns the sample it plays on. */
int sound_play_then(int id, void (*fn)(int))
{
    int sample = sound_play(id);
    if (sample < sample_count)
        AIL_register_EOS_callback(sample_handles[sample], fn);
    return sample;
}

/* Plays a sound on the sample given (one that has just ended, say) and has fn called when it
 * ends. Not while sound effects are off. */
void sound_replay(int sample, int id, void (*fn)(int))
{
    if (!(sound_flags & 0x10) && sound_table[id].start) {
        AIL_init_sample(sample);
        AIL_set_sample_type(sample, 0, 0);
        AIL_set_sample_address(sample, sound_table[id].start, sound_table[id].len);
        AIL_set_sample_playback_rate(sample, 11025);
        AIL_set_sample_volume(sample, 100);
        AIL_start_sample(sample);
        AIL_register_EOS_callback(sample, fn);
    }
}

/* Stops a sample. */
void sound_stop(int sample)
{
    if ((sound_flags & 8) && sample < sample_count)
        AIL_end_sample(sample_handles[sample]);
}

/* Sound effects off (the samples playing stopped) or on again. */
void sound_effects_toggle(void)
{
    long i;

    if (sound_flags & 8) {
        if (!(sound_flags & 0x10)) {
            sound_flags |= 0x10;
            sound_effects_on = 0;
            for (i = 0; i < sample_count; i++)
                if (AIL_sample_status(sample_handles[i]) != SMP_DONE)
                    AIL_end_sample(sample_handles[i]);
        } else if ((sound_flags & 8) && digital_driver) {
            sound_flags &= ~0x10;
            sound_effects_on = 1;
        }
    }
}

/* XMI\name into buf as song id, at most max bytes; returns where the next one goes. A file
 * missing or too big: text mode, a message, exit. */
char *music_load(char *name, int id, char *buf, int max)
{
    char path[20];
    long size;

    strcpy(path, "XMI\\");
    strcat(path, name);
    sound_file = fopen(path, "rb");
    if (!sound_file) {
        set_text_mode();
        puts(name);
        wait_key_or_time();
        game_exit(-1);
    }
    fseek(sound_file, 0, SEEK_END);
    size = ftell(sound_file);
    fseek(sound_file, 0, SEEK_SET);
    if (size > max) {
        fclose(sound_file);
        set_text_mode();
        printf("song buffer overflow: %s\n", name);
        wait_key_or_time();
        game_exit(-1);
    } else {
        fread(buf, 1, size, sound_file);
        fclose(sound_file);
        song_table[id].start = buf;
        song_table[id].len = size;
    }
    if (buf + size - song_buffer > song_buffer_peak)
        song_buffer_peak = buf + size - song_buffer;
    return buf + size;
}

/* Plays a song (the one before stopped), looped as many times as asked (0: for ever). */
void music_play(int song, int loops)
{
    if (!(sound_flags & 4) && music_sequence) {
        if (AIL_sequence_status(music_sequence) != SEQ_DONE)
            AIL_end_sequence(music_sequence);
        if (song < 8 && song_table[song].start
            && AIL_init_sequence(music_sequence, song_table[song].start, 0) > 0) {
            AIL_start_sequence(music_sequence);
            AIL_set_sequence_loop_count(music_sequence, loops);
            AIL_set_sequence_volume(music_sequence, 127, 0);
        }
    }
}

/* The song's volume, reached over ms milliseconds. */
void music_set_volume(int volume, int ms)
{
    if (!(sound_flags & 4) && music_sequence && AIL_sequence_status(music_sequence) != SEQ_DONE)
        AIL_set_sequence_volume(music_sequence, volume, ms);
}

/* The song's volume to another over ms milliseconds, the one it had kept for music_unfade. */
void music_fade(int volume, int ms)
{
    if (!(sound_flags & 4) && music_sequence && AIL_sequence_status(music_sequence) != SEQ_DONE) {
        music_saved_volume = AIL_sequence_volume(music_sequence);
        AIL_set_sequence_volume(music_sequence, volume, ms);
    }
}

/* The song's volume back to what it was before music_fade, over ms milliseconds. */
void music_unfade(int ms)
{
    if (!(sound_flags & 4) && music_sequence && AIL_sequence_status(music_sequence) != SEQ_DONE)
        AIL_set_sequence_volume(music_sequence, music_saved_volume, ms);
}

/* Stops the song. */
void music_stop(void)
{
    if (!(sound_flags & 4) && music_sequence && AIL_sequence_status(music_sequence) != SEQ_DONE)
        AIL_end_sequence(music_sequence);
}

/* 1 if no song is playing. */
int music_ended(void)
{
    if ((sound_flags & 4) || !music_sequence)
        return 1;
    if (AIL_sequence_status(music_sequence) != SEQ_PLAYING)
        return 1;
    return 0;
}

/* Music off (the song paused) or on again (where it was). */
void music_toggle(void)
{
    if (music_sequence) {
        if (!(sound_flags & 4)) {
            sound_flags |= 4;
            if (AIL_sequence_status(music_sequence) != SEQ_DONE)
                AIL_stop_sequence(music_sequence);
        } else if ((sound_flags & 2) && midi_driver) {
            sound_flags &= ~4;
            if (AIL_sequence_status(music_sequence) == SEQ_STOPPED)
                AIL_resume_sequence(music_sequence);
        }
    }
}
