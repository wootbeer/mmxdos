package io.github.wootbeer.mmxdos;

import org.libsdl.app.SDLActivity;

/** The game itself: port/main.c, in libmain.so. */
public class Game extends SDLActivity {
    @Override protected String[] getLibraries() { return new String[] { "SDL2", "main" }; }

    @Override protected String[] getArguments() {
        return new String[] { "--game", Start.folder(this).getPath() };
    }

    /** SDL's own state is static, and doesn't outlive a game that has ended. */
    @Override protected void onDestroy() {
        boolean ended = isFinishing();
        super.onDestroy();
        if (ended)
            System.exit(0);
    }
}
