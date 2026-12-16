package com.gta4port;

import java.io.File;
import java.io.IOException;
import java.nio.file.Files;
import java.nio.charset.StandardCharsets;

// The stock renderer polls these files once per second. Keep prior overrides
// beside them while this profile runs, including across a crash.
final class StableProfile {
    static final String[][] switches = {
        {"quality","nativa"}, {"draw_distance_auto","0"}, {"frame_limit","30"},
        {"fog","550"}, {"draw_distance","0.6"}, {"density","0.15"},
        {"shadows","0"}, {"shadow_cascades","1"}, {"shadow_size","192"},
        {"shadow_min","36"}, {"reuse_lighting","0"}
    };
    static final String options = " GTA4_LAUNCHER_CVARS=gta4_frame_limit=30,gta4_dynamic_draw_distance=false,"
        + "gta4_draw_distance_scale=0.6,gta4_fog_distance=550,gta4_population_scale=0.15,"
        + "gta4_native_shadow_interval=0,gta4_resolution_quality=nativa,gta4_native_reuse_lighting_real=false,"
        + "gta4_native_water_reflection_interval=4,gta4_native_environment_reflection_interval=4,gta4_reflection_aa=off";
    static void restore(File dir) throws IOException {
        if (dir == null) throw new IOException("Storage unavailable");
        for (String[] entry : switches) {
            File dest = new File(dir,entry[0]);
            File old = new File(dir,".x9a-old-"+entry[0]);
            File absent = new File(dir,".x9a-absent-"+entry[0]);
            if (old.isFile()) {
                if (!old.renameTo(dest)) throw new IOException("Could not restore "+entry[0]);
            } else if (absent.isFile()) {
                Files.deleteIfExists(dest.toPath());
                Files.delete(absent.toPath());
            }
        }
    }
    static void enable(File dir) throws IOException {
        restore(dir);
        try {
            for (String[] entry : switches) {
                File dest = new File(dir,entry[0]);
                if (dest.exists()) {
                    if (!dest.isFile() || !dest.renameTo(new File(dir,".x9a-old-"+entry[0])))
                        throw new IOException("Could not save "+entry[0]);
                } else {
                    Files.createFile(new File(dir,".x9a-absent-"+entry[0]).toPath());
                }
                Files.write(dest.toPath(),(entry[1]+"\n").getBytes(StandardCharsets.US_ASCII));
            }
        } catch (IOException e) {
            restore(dir);
            throw e;
        }
    }
}
