#!/usr/bin/env python3
"""Embed exactly the manifest-pinned Scripture release, no network requests."""
from pathlib import Path
import hashlib, json, base64
p=Path(__file__).resolve().parents[1]
m=json.loads((p/'RELEASE-MANIFEST.json').read_text()); raw=(p/m['firmware_file']).read_bytes()
assert hashlib.sha256(raw).hexdigest()==m['firmware_sha256'] and len(raw)==m['firmware_bytes']
assert m['identity']=='FM-1_2717' and not m['cpu1_offload']
s=(p/'tools/scripture_webinstaller_template.html').read_text()
s=s.replace('__SCRIPTURE_VERSION__','V'+m['version']).replace('__SCRIPTURE_FW_FILE__',m['firmware_file'])
s=s.replace('__SCRIPTURE_FW_BASE64__',base64.b64encode(raw).decode()).replace('__SCRIPTURE_FW_HASH__',m['firmware_sha256']).replace('__SCRIPTURE_FW_LENGTH__',str(len(raw)))
(p/'WebInstaller.html').write_text(s)
