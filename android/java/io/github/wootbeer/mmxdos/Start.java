package io.github.wootbeer.mmxdos;

import android.app.Activity;
import android.content.ContentResolver;
import android.content.Context;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.os.Bundle;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.view.Gravity;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;

/** Goes on to the game if its files are here, else asks for their folder and copies them. */
public class Start extends Activity {
    private static final String PROGRAM = "MMXRUN.EXE";
    private static final int CHOOSE = 1;
    private TextView said;
    private Button button;
    private int copied;

    static File folder(Context c) {
        File own = c.getExternalFilesDir(null);
        return new File(own != null ? own : c.getFilesDir(), "gamefiles");
    }

    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        if (has(folder(this))) {
            play();
            return;
        }
        int edge = (int) (24 * getResources().getDisplayMetrics().density);
        LinearLayout all = new LinearLayout(this);
        all.setOrientation(LinearLayout.VERTICAL);
        all.setGravity(Gravity.CENTER);
        all.setPadding(edge, edge, edge, edge);
        said = new TextView(this);
        said.setTextSize(17);
        said.setText(R.string.choose);
        all.addView(said);
        button = new Button(this);
        button.setText(R.string.button);
        button.setOnClickListener(v -> startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE), CHOOSE));
        LinearLayout.LayoutParams at = new LinearLayout.LayoutParams(-2, -2);
        at.topMargin = edge;
        all.addView(button, at);
        ScrollView page = new ScrollView(this);
        page.setFillViewport(true);
        page.addView(all);
        setContentView(page);
        button.requestFocus();
    }

    private static boolean has(File folder) {
        String[] names = folder.list();
        if (names != null)
            for (String n : names)
                if (n.equalsIgnoreCase(PROGRAM))
                    return true;
        return false;
    }

    private void play() {
        startActivity(new Intent(this, Game.class));
        finish();
    }

    @Override protected void onActivityResult(int request, int result, Intent data) {
        if (request != CHOOSE || result != RESULT_OK || data == null || data.getData() == null)
            return;
        Uri tree = data.getData();
        button.setEnabled(false);
        new Thread(() -> take(tree)).start();
    }

    private static class Entry { String id, name; boolean folder; }

    private ArrayList<Entry> list(Uri tree, String id) throws IOException {
        ArrayList<Entry> found = new ArrayList<>();
        String[] what = { Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE };
        try (Cursor c = getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree, id), what, null, null, null)) {
            while (c != null && c.moveToNext()) {
                Entry e = new Entry();
                e.id = c.getString(0);
                e.name = c.getString(1);
                e.folder = Document.MIME_TYPE_DIR.equals(c.getString(2));
                // a name is only ever a name: nothing outside the folder is written
                if (e.id != null && e.name != null && !e.name.isEmpty() && !e.name.contains("/") && !e.name.startsWith("."))
                    found.add(e);
            }
        }
        return found;
    }

    /** To a folder beside, renamed when it's whole: half of it is never taken for the game. */
    private void take(Uri tree) {
        File to = folder(this), part = new File(to.getParentFile(), "gamefiles.part");
        String wrong = null;
        try {
            String id = DocumentsContract.getTreeDocumentId(tree);
            boolean here = false;
            for (Entry e : list(tree, id))
                here |= !e.folder && e.name.equalsIgnoreCase(PROGRAM);
            if (!here)
                wrong = getString(R.string.none);
            else {
                copied = 0;
                remove(part);
                copy(tree, id, part, 0);
                if (to.exists() && !has(to))
                    remove(to);
                if (!part.renameTo(to))
                    throw new IOException(to.getPath());
            }
        } catch (IOException | RuntimeException e) {
            wrong = getString(R.string.failed, String.valueOf(e.getMessage()));
        }
        final String text = wrong;
        runOnUiThread(() -> {
            if (isFinishing())
                return;
            if (text == null)
                play();
            else {
                said.setText(text);
                button.setEnabled(true);
            }
        });
    }

    private void copy(Uri tree, String id, File to, int depth) throws IOException {
        ContentResolver files = getContentResolver();
        byte[] buffer = new byte[65536];

        if (!to.isDirectory() && !to.mkdirs())
            throw new IOException(to.getPath());
        for (Entry e : list(tree, id)) {
            File f = new File(to, e.name);
            if (e.folder) {
                if (depth < 4)
                    copy(tree, e.id, f, depth + 1);
                continue;
            }
            try (InputStream in = files.openInputStream(DocumentsContract.buildDocumentUriUsingTree(tree, e.id));
                 OutputStream out = new FileOutputStream(f)) {
                if (in == null)
                    throw new IOException(e.name);
                for (int n; (n = in.read(buffer)) > 0; )
                    out.write(buffer, 0, n);
            }
            final int n = ++copied;
            runOnUiThread(() -> said.setText(getString(R.string.copying, n)));
        }
    }

    private static void remove(File f) {
        File[] in = f.listFiles();
        if (in != null)
            for (File each : in)
                remove(each);
        f.delete();
    }
}
