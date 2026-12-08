from pathlib import Path
from PIL import Image
import json,zipfile,io,sys
root=Path(__file__).resolve().parents[1]
m=json.loads((root/'assets/scripture-mouth-map.json').read_text());data=Path(sys.argv[1]).read_bytes();n=len(m['frames']);assert len(data)==n*5*7200
with zipfile.ZipFile(root/'assets/scripture-mouth-source.zip') as z:
 for p in range(5):
  for i,path in enumerate(m['frames']):
   off=(p*n+i)*7200; im=Image.frombytes('1',(240,240),data[off:off+7200]); src=Image.open(io.BytesIO(z.read(path)));assert im.crop((8,50,232,80)).tobytes()==src.tobytes(),(p,i,path)
print(f'PASS {n*5} native mouth strips exactly equal to supplied 224x30 source PNG')
