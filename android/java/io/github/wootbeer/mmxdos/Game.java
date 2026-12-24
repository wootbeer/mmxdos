package io.github.wootbeer.mmxdos;

import android.content.Intent;
import android.os.Build;
import android.view.Display;
import android.view.WindowManager;
import java.nio.charset.StandardCharsets;
import org.libsdl.app.SDLActivity;

/** The game itself: port/main.c, in libmain.so. */
public class Game extends SDLActivity {
    @Override protected String[] getLibraries() { return new String[] { "SDL2", "main" }; }

    @Override protected String[] getArguments() {
        return new String[] { "--game", Start.folder(this).getPath() };
    }

    /** The screen's pictures a second, the nearest it has at its size now: called by port/phone.c. 0: as it likes. */
    public void screenRate(int hz) {
        if (Build.VERSION.SDK_INT < 23)
            return;
        runOnUiThread(() -> {
            Display screen = getWindowManager().getDefaultDisplay();
            Display.Mode now = screen.getMode(), best = null;
            for (Display.Mode m : screen.getSupportedModes())
                if (m.getPhysicalWidth() == now.getPhysicalWidth() && m.getPhysicalHeight() == now.getPhysicalHeight() &&
                    (best == null || Math.abs(m.getRefreshRate() - hz) < Math.abs(best.getRefreshRate() - hz)))
                    best = m;
            WindowManager.LayoutParams p = getWindow().getAttributes();
            p.preferredDisplayModeId = hz == 0 || best == null ? 0 : best.getModeId();
            getWindow().setAttributes(p);
        });
    }

    /** Asks where to send the log: called by port/phone.c. */
    public void share(byte[] text) {
        Intent send = new Intent(Intent.ACTION_SEND).setType("text/plain")
            .putExtra(Intent.EXTRA_SUBJECT, "mmxdos-log.txt").putExtra(Intent.EXTRA_TEXT, new String(text, StandardCharsets.UTF_8));
        runOnUiThread(() -> startActivity(Intent.createChooser(send, null)));
    }

    /** SDL's own state is static, and doesn't outlive a game that has ended. */
    @Override protected void onDestroy() {
        boolean ended = isFinishing();
        super.onDestroy();
        if (ended)
            System.exit(0);
    }
}
