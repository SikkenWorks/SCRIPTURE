from pathlib import Path
from PIL import Image
import zipfile,io,sys
root=Path(__file__).resolve().parents[1]
data=Path(sys.argv[1]).read_bytes();assert len(data)==9*5*7200
with zipfile.ZipFile(root/'assets/scripture-witness-source.zip') as z:
 for p in range(5):
  for i,name in enumerate(sorted(z.namelist())):
   off=(p*9+i)*7200;im=Image.frombytes('1',(240,240),data[off:off+7200]);src=Image.open(io.BytesIO(z.read(name)));assert im.crop((8,50,232,80)).tobytes()==src.tobytes(),(p,i,name)
print('PASS 45 exact native Witness strips, 302400 pixels')
