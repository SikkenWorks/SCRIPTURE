#!/usr/bin/env python3
import csv,statistics as st,sys
with open(sys.argv[1]) as f: old=list(csv.reader(f))
with open(sys.argv[2]) as f: new=list(csv.reader(f))
assert len(old)==len(new)==2040
for h in (0,20,100):
 pairs=[(a,b) for a,b in zip(old,new) if a[0]=='G' and int(a[3])==h and int(a[6]) in (24,25,26,27,29,35,36)]
 assert len(pairs)==504
 assert all(a[:11]==b[:11] and a[13]==b[13] for a,b in pairs)
 assert all(int(b[12])>=int(a[12]) for a,b in pairs)
 if h==0:assert all(a==b for a,b in pairs)
 if h==20:assert all(int(b[12])>int(a[12]) for a,b in pairs)
 if h==100:assert all(int(b[12])==65536 for a,b in pairs)
 print('Gesture',h,'cases',len(pairs),'mean phase old/new',st.mean(int(a[12])/65536 for a,b in pairs),st.mean(int(b[12])/65536 for a,b in pairs))
for a,b in zip(old,new):
 if a[0]=='G' and (int(a[3])==0 or int(a[6]) in (23,30)):assert a==b
for h in (0,20,100):
 pairs=[(a,b) for a,b in zip(old,new) if a[0]=='L' and int(a[2])==h and int(a[1])<6 and int(a[4])==6]
 assert len(pairs)==12
 assert all(a[:6]==b[:6] and a[7]==b[7] for a,b in pairs)
 if h:assert all(int(b[-1])<=int(a[-1]) for a,b in pairs) and any(int(b[-1])<int(a[-1]) for a,b in pairs)
 print('Gain',h,'cases',len(pairs),'mean samples old/new',st.mean(int(a[-1]) for a,b in pairs),st.mean(int(b[-1]) for a,b in pairs))
for a,b in zip(old,new):
 if a[0]=='L' and (int(a[2])==0 or int(a[1])>=6 or int(a[4])==7):assert a==b
print('PASS context/gain comparison')
