#!/usr/bin/env python3
"""Pack supplied 224x30 1-bit phonetic art, preserving every pixel.
Only common direct transitions are embedded; no decoding or resize on FM1.
"""
import io,json,re,sys,zipfile,hashlib
from pathlib import Path
from PIL import Image
root=Path(__file__).resolve().parents[1]
source=Path(sys.argv[1]) if len(sys.argv)>1 else root/'assets/scripture-mouth-source.zip'
src=root/'vendor/etch-v1.88-source/firmware/fm1-native'
with zipfile.ZipFile(source) as z:
    m=json.loads(z.read('manifest.json')); assert (m['width'],m['height'],m['bit_depth'])==(224,30,1)
    poses=m['pose_order']; assert len(poses)==16 and poses[0]=='REST'
    # The entire source has black margins outside x=40..191. Crop storage
    # only, restore exactly at display x=48..199 (8+40). No visual crop.
    frames=[]; ids={}; paths=[]
    def add(name):
        im=Image.open(io.BytesIO(z.read(name))); assert im.mode=='1' and im.size==(224,30),name
        assert not im.crop((0,0,40,30)).getbbox() and not im.crop((192,0,224,30)).getbbox(),name
        raw=im.crop((40,0,192,30)).tobytes(); assert len(raw)==570
        if raw not in ids: ids[raw]=len(frames);frames.append(raw);paths.append(name)
        return ids[raw]
    for i,p in enumerate(poses):assert add(f'VISEMES/{p}.png')==i
    names=re.search(r'scripture_phone_names\[41\]=\{([^}]+)\}',(src/'scripture_phonemes.h').read_text()).group(1)
    names=re.findall(r'"([A-Z]+)"',names);assert len(names)==41 and names[-2:]==['SIL','END']
    aliases={'EE':'IY','OH':'OW','OO':'UW'}
    phones=[]; partial=[]
    for n in names[:-1]:
        p=m['phonemes'][aliases.get(n,n)]['visemes'];a=poses.index(p[0]);b=poses.index(p[-1]);phones.append((a,b))
        partial.append(add(f'TRANSITIONS/{p[0]}__{p[-1]}/frame_000.png') if a!=b else a)
    # Common bidirectional vowel/consonant pairs, chosen by mouth classes.
    # All other phonemes still use their exact target directly.
    pairs=set()
    core=['AA','AH','EH','IY','MBP','L','AO']
    pairs.update((a,b) for a in core for b in core if a!=b)
    pairs.update((a,b) for a in ['MBP','FV','TH','SH'] for b in ['AA','AH','IY','UW'] if a!=b)
    pairs.update((b,a) for a in ['MBP','FV','TH','SH'] for b in ['AA','AH','IY','UW'] if a!=b)
    pairs.update((poses[a],poses[b]) for a,b in phones if a!=b)
    trans=[[0]*16 for _ in poses]
    for a,b in sorted(pairs):trans[poses.index(a)][poses.index(b)]=add(f'TRANSITIONS/{a}__{b}/frame_001.png')
    assert len(frames)<256
lines=['/* Generated losslessly from user-supplied phonetic sprites. */','#ifndef SCRIPTURE_MOUTH_FRAMES_H','#define SCRIPTURE_MOUTH_FRAMES_H','#include <stdint.h>',f'#define SCR_MOUTH_COUNT {len(frames)}u','#define SCR_MOUTH_POSES 16u','#define SCR_MOUTH_WIDTH 224u','#define SCR_MOUTH_HEIGHT 30u','#define SCR_MOUTH_BYTES 19u','#define SCR_MOUTH_XBYTE 6u','static const uint8_t scr_mouth_phone[40][2]={']
lines += [' {'+str(a)+','+str(b)+'}, /* '+n+' */' for n,(a,b) in zip(names,phones)]
lines+=['};','static const uint8_t scr_mouth_partial[40]={'+','.join(map(str,partial))+'};','static const uint8_t scr_mouth_transition[16][16]={']
lines+=[' {'+','.join(map(str,r))+'},' for r in trans]
lines+=['};','static const uint8_t scr_mouth_frames[SCR_MOUTH_COUNT][SCR_MOUTH_HEIGHT][SCR_MOUTH_BYTES]={']
for raw in frames:
    lines.append(' {')
    for j in range(0,570,19):lines.append('  {'+','.join(f'0x{x:02x}' for x in raw[j:j+19])+'},')
    lines.append(' },')
lines+=['};','#endif',''];(src/'scripture_mouth_frames.h').write_text('\n'.join(lines))
(root/'assets/scripture-mouth-map.json').write_text(json.dumps({'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest(),'frames':paths,'phone_names':names[:-1],'phone_poses':phones,'partial':partial,'transitions':trans},indent=2)+'\n')
print(f'{len(frames)} unique frames, {len(pairs)} direct transitions, {len(frames)*570+80+40+256} bytes total art/mapping')
