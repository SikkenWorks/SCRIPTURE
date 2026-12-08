import csv,sys
old,new=[list(csv.reader(open(p))) for p in sys.argv[1:]]
assert len(old)==len(new)==4608
changed=0;eligible=0; unchanged=0
for aa,bb in zip(old,new):
 a,b=list(map(int,aa)),list(map(int,bb));assert a[:6]==b[:6] and a[8]==b[8]
 profile,mode,h,phone,ctx,rate,closure,floor,total=a
 eligible_case=profile<6 and mode==0 and h>0 and phone in (15,17,20,23,28,32) and (ctx==0 or (ctx==1 and phone in (23,28,32)))
 if eligible_case:
  reduce=25 if phone in (15,17,20) else 12
  expected=closure-closure*h*reduce//10000 if ctx==0 else closure-closure*h//500
  expected_floor=floor if ctx==0 else floor-floor*h//200
  assert b[6:8]==[expected,expected_floor] and b[6]<closure
  eligible+=1
 else:
  assert a==b,(a,b);unchanged+=1
 if a!=b:changed+=1
print(f'PASS {len(old)} cases: {eligible} context-sensitive stop improvements, {unchanged} unchanged; all durations unchanged')
