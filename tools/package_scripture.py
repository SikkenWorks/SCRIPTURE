#!/usr/bin/env python3
from pathlib import Path
import hashlib,json,sys,shutil
root=Path(__file__).resolve().parents[1]
native=root/'vendor/etch-v1.88-source'
sys.path.insert(0,str(native/'tools'))
import fm1_fwsc as fw
sha=lambda x:hashlib.sha256(x).hexdigest()
ref=root/'reference/firmware/RUPTURE-V2.1.5-STABLE.fwsc'
assert not fw.verify_fwsc(ref)[1]
assets=fw.extract_stock_assets(ref)
old={e['name']:e['data'] for e in fw.parse_ufw(ref.read_bytes())['entries']}
b=native/'build/fm1-native-storage-updater-uac48-p05'
app=(b/'app.bin').read_bytes(); opts=json.loads((b/'native-build-options.json').read_text())
assert opts['version']=='RUPTURE SCRIPTURE V0.56' and opts['app_sha256']==sha(app)
assert opts['product']=='FM-1_2717' and b'FM-1_2717\x00' in app
assert opts['storage_writes'] and opts['ota_writes'] and not opts['cpu1_audio_offload_enabled']
assert len(app)<=581564 and not fw.validate_app_binary(app)
flash=fw.build_flash_image_from_assets(app,assets['uboot'],assets['cfg_tool'],assets['eq_cfg'],assets['key'],isd_config=assets['isd_config'],flash_header_payload=assets['flash_header_payload'])
assert len(flash)==0x93000 and flash[:0x4000]==old['flash.bin'][:0x4000]
pkg=fw.build_fwsc(flash,assets['ota'],'FM-1_2717')
out=root/'RUPTURE-SCRIPTURE-V0.56.fwsc';out.write_bytes(pkg)
assert not fw.verify_fwsc(out)[1]
parsed=fw.parse_ufw(pkg)
assert parsed['product']=='FM-1_2717'
entries={e['name']:e['data'] for e in parsed['entries']}
assert entries['ota.bin']==old['ota.bin'] and entries['flash.bin']==flash
for path in (root/'native-build').glob('*'):
 if path.is_file():path.unlink()
for name in ['app.bin','app.bin.audit.json','native-build-options.json']:shutil.copy2(b/name,root/'native-build'/name)
manifest=dict(version='0.56',name='RUPTURE SCRIPTURE',baseline='RUPTURE V2.1.5 STABLE',firmware_file=out.name,firmware_bytes=len(pkg),firmware_sha256=sha(pkg),app_bytes=len(app),app_sha256=sha(app),app_headroom_bytes=581564-len(app),reference_firmware_sha256=sha(ref.read_bytes()),boot_header_unchanged=True,ota_loader_unchanged=True,storage_writes=True,ota_writes=True,cpu1_offload=False,hardware_verified=False,release_ready=False,identity='FM-1_2717',installer_revision='2',hardware_testing_user_report='User reports testing every iteration on their own FM-1 hardware; no independent physical validation performed here.')
(root/'RELEASE-MANIFEST.json').write_text(json.dumps(manifest,indent=2)+'\n')
print(json.dumps(manifest,indent=2))
