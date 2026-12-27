package com.rxmii6z.renewedbench;

import android.app.Activity;
import android.content.Intent;
import android.graphics.Color;
import android.graphics.Typeface;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.OutputStream;

/** Runs the speed test (a small native program, in 64 then 32 bits) and shows what it prints. No permission, no network. */
public class MainActivity extends Activity {
  private static final String TAG = "RenewedBench";
  private final StringBuilder text = new StringBuilder();
  private TextView view;
  private Button start, share;

  @Override
  protected void onCreate(Bundle state) {
    super.onCreate(state);
    getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
    final int pad = (int) (16 * getResources().getDisplayMetrics().density);
    LinearLayout root = new LinearLayout(this);
    root.setOrientation(LinearLayout.VERTICAL);
    root.setPadding(pad, pad * 2, pad, pad);
    root.setBackgroundColor(Color.rgb(24, 18, 14));
    root.setFitsSystemWindows(true);

    start = new Button(this);
    start.setText("Start the test (about 1-2 min)");
    start.setOnClickListener(v -> run());
    root.addView(start);

    view = new TextView(this);
    view.setTypeface(Typeface.MONOSPACE);
    view.setTextSize(12);
    view.setTextColor(Color.rgb(246, 239, 224));
    view.setTextIsSelectable(true);
    ScrollView scroll = new ScrollView(this);
    scroll.addView(view);
    root.addView(scroll, new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT, 0, 1));

    share = new Button(this);
    share.setText("Share the result");
    share.setEnabled(false);
    share.setOnClickListener(v -> {
      Intent i = new Intent(Intent.ACTION_SEND).setType("text/plain").putExtra(Intent.EXTRA_TEXT, text.toString());
      startActivity(Intent.createChooser(i, "Share the result"));
    });
    root.addView(share);
    setContentView(root);
    view.setText("Measures how fast this phone can simulate RenewedEngine's engine sounds.\n\n"
        + "Close your other apps, unplug the charger, then press Start. There is no sound: it only measures the speed.");
  }

  private void run() {
    start.setEnabled(false);
    share.setEnabled(false);
    text.setLength(0);
    print("RenewedEngine speed test 1.0");
    print(Build.MANUFACTURER + " " + Build.MODEL + ", Android " + Build.VERSION.RELEASE);
    print("chip: " + (Build.VERSION.SDK_INT >= 31 ? Build.SOC_MANUFACTURER + " " + Build.SOC_MODEL : Build.HARDWARE)
        + ", " + Runtime.getRuntime().availableProcessors() + " cores");
    new Thread(() -> {
      try {
        File data = new File(getFilesDir(), "data");
        new File(data, "Realistic").mkdirs();
        for (String f : new String[] {"Realistic/engines.json", "Realistic/exhausts.json", "Realistic/vehicles.json"}) copy(f, new File(data, f));
        for (String name : new String[] {"libbench64.so", "libbench32.so"}) {
          File exe = new File(getApplicationInfo().nativeLibraryDir, name);
          if (!exe.exists()) continue;
          print("");
          try {
            exec(exe, data);
          } catch (IOException e) {  // many recent phones no longer run 32-bit programs
            print(name.contains("32") ? "[32-bit] not supported by this phone" : "error: " + e.getMessage());
          }
        }
        print("");
        print("Done. Thank you!");
      } catch (Exception e) {
        print("error: " + e);
      }
      runOnUiThread(() -> { start.setEnabled(true); share.setEnabled(true); });
    }).start();
  }

  private void exec(File exe, File data) throws Exception {
    Process p = new ProcessBuilder(exe.getPath(), data.getPath()).redirectErrorStream(true).start();
    try (BufferedReader r = new BufferedReader(new InputStreamReader(p.getInputStream()))) {
      for (String s; (s = r.readLine()) != null; ) print(s);
    }
    int code = p.waitFor();
    if (code != 0) print("stopped with code " + code);
  }

  private void copy(String asset, File to) throws IOException {
    try (InputStream in = getAssets().open(asset); OutputStream out = new FileOutputStream(to)) {
      byte[] buf = new byte[16384];
      for (int n; (n = in.read(buf)) > 0; ) out.write(buf, 0, n);
    }
  }

  private void print(String s) {
    Log.i(TAG, s);
    runOnUiThread(() -> { text.append(s).append('\n'); view.setText(text); });
  }
}
