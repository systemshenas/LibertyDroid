package com.gta4port;
import java.nio.file.*;
import java.io.*;
public class StableProfileTest {
 public static void main(String[] args) throws Exception {
    Path p=Files.createTempDirectory("x9a");
    File dir=p.toFile();
    Files.writeString(p.resolve("quality"),"bateria\n");
    Files.writeString(p.resolve("fog"),"300\n");
    Files.writeString(p.resolve("save_gta4"),"unchanged");
    for(int i=0;i<3;i++){
      StableProfile.enable(dir);
      for(String[] pair:StableProfile.switches) assert Files.readString(p.resolve(pair[0])).trim().equals(pair[1]);
      StableProfile.restore(dir);
      assert Files.readString(p.resolve("quality")).equals("bateria\n");
      assert Files.readString(p.resolve("fog")).equals("300\n");
      assert Files.readString(p.resolve("save_gta4")).equals("unchanged");
      assert dir.list().length==3;
    }
    Files.createDirectory(p.resolve("density"));
    try {StableProfile.enable(dir);throw new AssertionError();}catch(IOException expected){}
    assert dir.list().length==4;
    assert Files.readString(p.resolve("fog")).equals("300\n");
    System.out.println("PASS: profile, restart recovery, rollback, unrelated file");
 }
}
