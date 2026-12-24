package io.github.wootbeer.mmxdos;

import android.database.Cursor;
import android.database.MatrixCursor;
import android.os.CancellationSignal;
import android.os.ParcelFileDescriptor;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.provider.DocumentsContract.Root;
import android.provider.DocumentsProvider;
import android.webkit.MimeTypeMap;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.util.Locale;

/** The app's own files in Android's Files app: the saves, and where music, pack and SoundFonts go. A document's id is its
 *  path from the app's folder, "" for that. */
public class Files extends DocumentsProvider {
    private static final String[] ROOT = { Root.COLUMN_ROOT_ID, Root.COLUMN_DOCUMENT_ID, Root.COLUMN_TITLE, Root.COLUMN_FLAGS,
        Root.COLUMN_ICON };
    private static final String[] DOCUMENT = { Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE,
        Document.COLUMN_FLAGS, Document.COLUMN_SIZE, Document.COLUMN_LAST_MODIFIED };
    private static final String TOP = "/";

    @Override public boolean onCreate() { return true; }

    private File top() throws IOException {
        File own = getContext().getExternalFilesDir(null);
        return (own != null ? own : getContext().getFilesDir()).getCanonicalFile();
    }

    /** Never one outside the app's folder, whatever the id says. */
    private File file(String id) throws FileNotFoundException {
        try {
            File top = top(), f = new File(top, id).getCanonicalFile();
            if (f.equals(top) || f.getPath().startsWith(top.getPath() + "/"))
                return f;
        } catch (IOException e) { /* below */ }
        throw new FileNotFoundException(id);
    }

    private String id(File f) throws FileNotFoundException {
        try {
            String top = top().getPath(), path = f.getCanonicalPath();
            return path.equals(top) ? TOP : path.substring(top.length() + 1);
        } catch (IOException e) {
            throw new FileNotFoundException(f.getName());
        }
    }

    private static String type(File f) {
        String name = f.getName().toLowerCase(Locale.ROOT), type = null;
        if (f.isDirectory())
            return Document.MIME_TYPE_DIR;
        if (name.lastIndexOf('.') >= 0)
            type = MimeTypeMap.getSingleton().getMimeTypeFromExtension(name.substring(name.lastIndexOf('.') + 1));
        return type != null ? type : "application/octet-stream";
    }

    private void add(MatrixCursor to, File f) throws FileNotFoundException {
        boolean top = id(f).equals(TOP);
        int can = f.isDirectory() ? Document.FLAG_DIR_SUPPORTS_CREATE : Document.FLAG_SUPPORTS_WRITE;
        if (!top)
            can |= Document.FLAG_SUPPORTS_DELETE | Document.FLAG_SUPPORTS_RENAME;
        MatrixCursor.RowBuilder row = to.newRow();
        row.add(Document.COLUMN_DOCUMENT_ID, id(f));
        row.add(Document.COLUMN_DISPLAY_NAME, top ? getContext().getString(R.string.app_name) : f.getName());
        row.add(Document.COLUMN_MIME_TYPE, type(f));
        row.add(Document.COLUMN_FLAGS, can);
        row.add(Document.COLUMN_SIZE, f.isDirectory() ? null : f.length());
        row.add(Document.COLUMN_LAST_MODIFIED, f.lastModified());
    }

    @Override public Cursor queryRoots(String[] columns) {
        MatrixCursor all = new MatrixCursor(columns != null ? columns : ROOT);
        MatrixCursor.RowBuilder row = all.newRow();
        row.add(Root.COLUMN_ROOT_ID, "app");
        row.add(Root.COLUMN_DOCUMENT_ID, TOP);
        row.add(Root.COLUMN_TITLE, getContext().getString(R.string.app_name));
        row.add(Root.COLUMN_FLAGS, Root.FLAG_SUPPORTS_CREATE | Root.FLAG_LOCAL_ONLY | Root.FLAG_SUPPORTS_IS_CHILD);
        row.add(Root.COLUMN_ICON, R.mipmap.icon);
        return all;
    }

    @Override public Cursor queryDocument(String id, String[] columns) throws FileNotFoundException {
        MatrixCursor one = new MatrixCursor(columns != null ? columns : DOCUMENT);
        File f = file(id);
        if (!f.exists())
            throw new FileNotFoundException(id);
        add(one, f);
        return one;
    }

    @Override public Cursor queryChildDocuments(String id, String[] columns, String order) throws FileNotFoundException {
        MatrixCursor all = new MatrixCursor(columns != null ? columns : DOCUMENT);
        File[] in = file(id).listFiles();
        if (in != null)
            for (File f : in)
                add(all, f);
        all.setNotificationUri(getContext().getContentResolver(), place(id));
        return all;
    }

    private android.net.Uri place(String id) {
        return DocumentsContract.buildChildDocumentsUri(getContext().getPackageName() + ".files", id);
    }

    private void changed(File folder) throws FileNotFoundException {
        getContext().getContentResolver().notifyChange(place(id(folder)), null);
    }

    @Override public boolean isChildDocument(String parent, String id) {
        try {
            File of = file(parent);
            for (File f = file(id).getParentFile(); f != null; f = f.getParentFile())
                if (f.equals(of))
                    return true;
        } catch (FileNotFoundException e) { /* no */ }
        return false;
    }

    @Override public ParcelFileDescriptor openDocument(String id, String mode, CancellationSignal stop) throws FileNotFoundException {
        return ParcelFileDescriptor.open(file(id), ParcelFileDescriptor.parseMode(mode));
    }

    /** A name is only ever a name. */
    private File named(File folder, String name) throws FileNotFoundException {
        if (name == null || name.isEmpty() || name.contains("/") || name.equals(".") || name.equals(".."))
            throw new FileNotFoundException(name);
        return new File(folder, name);
    }

    @Override public String createDocument(String parent, String type, String name) throws FileNotFoundException {
        File folder = file(parent), f = named(folder, name);
        int dot = name.lastIndexOf('.');
        for (int n = 2; f.exists(); n++)
            f = named(folder, dot > 0 ? name.substring(0, dot) + " (" + n + ")" + name.substring(dot) : name + " (" + n + ")");
        try {
            if (!(Document.MIME_TYPE_DIR.equals(type) ? f.mkdir() : f.createNewFile()))
                throw new FileNotFoundException(name);
        } catch (IOException e) {
            throw new FileNotFoundException(name);
        }
        changed(folder);
        return id(f);
    }

    @Override public String renameDocument(String id, String name) throws FileNotFoundException {
        File f = file(id), to = named(f.getParentFile(), name);
        if (id(f).equals(TOP) || to.exists() || !f.renameTo(to))
            throw new FileNotFoundException(name);
        changed(to.getParentFile());
        return id(to);
    }

    @Override public void deleteDocument(String id) throws FileNotFoundException {
        File f = file(id);
        if (id(f).equals(TOP) || !remove(f))
            throw new FileNotFoundException(id);
        changed(f.getParentFile());
    }

    private static boolean remove(File f) {
        File[] in = f.listFiles();
        if (in != null)
            for (File each : in)
                if (!remove(each))
                    return false;
        return f.delete();
    }
}
