from pathlib import Path
from zipfile import ZipFile
from PIL import Image
import sys
root=Path(__file__).resolve().parents[1]
raw=Path(sys.argv[1]).read_bytes();assert len(raw)==9*7200
with ZipFile(root/'assets/scripture-church-source.zip') as z:
 for i in range(9):
  with Image.open(z.open(f'frame_{i:03}.png')) as im:
   assert im.size==(240,240) and im.mode=='1'
   assert im.tobytes()==raw[i*7200:(i+1)*7200]
print('PASS all 518400 source pixels exactly identical to native renderer')
