import hashlib, zipfile, shutil
from pathlib import Path
assert hashlib.sha256(Path('release.apk').read_bytes()).hexdigest()=='757390269f341d7cc60f0591998ab1f629edc2a6081ed963fff3426ada093a60'
shutil.copyfile('out/base.apk','out/custom.apk')
with zipfile.ZipFile('release.apk') as old, zipfile.ZipFile('out/custom.apk','a') as new:
 for info in old.infolist():
  if info.filename.startswith(('lib/','assets/')):
   data=old.read(info)
   new.writestr(info.filename,data,compress_type=info.compress_type,compresslevel=5 if info.compress_type else None)
 new.write('out/dex/classes.dex','classes.dex',zipfile.ZIP_DEFLATED)
 new.write('out/libdisplay.so','lib/arm64-v8a/libdisplay.so',zipfile.ZIP_DEFLATED)
