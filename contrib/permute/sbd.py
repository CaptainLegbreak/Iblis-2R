# aligned side by side from sbs.sh output: sbd.py FILE  (ours | original, only lines that differ, with a little context)
import sys,re,difflib
L=[l.rstrip('\n') for l in open(sys.argv[1])]
a=[];b=[]
for l in L:
    if '|' not in l: print(l); continue
    x,y=l[2:].split('|',1); x=x.strip(); y=y.strip()
    if x: a.append(re.sub(r'\s+',' ',x))
    if y: b.append(re.sub(r'\s+',' ',y))
if 'int3' in b: b=b[:b.index('int3')]
def n(s,k=1):
    s=re.sub(r'\[rip[^\]]*\]','[rip]',s); s=re.sub(r'^(j\w+|call) .*',r'\1',s)
    return s
def cls(s):
    s=n(s); return re.sub(r'\b(r\d+[dwb]?|[er]?[abcd]x|[er]?[sd]i|[er]?bp|[abcd]l|xmm\d+)\b','R',s)
sm=difflib.SequenceMatcher(None,[cls(x) for x in a],[cls(x) for x in b],autojunk=False); c=0
for t,i1,i2,j1,j2 in sm.get_opcodes():
    if t=='equal':
        for i,j in zip(range(i1,i2),range(j1,j2)):
            if n(a[i])!=n(b[j]): print(f'r {a[i]:44}| {b[j]}'); c+=1
            elif '-a' in sys.argv: print(f'  {a[i]:44}| {b[j]}')
            else:
                pass
        if '-a' not in sys.argv: print(f'   .. {i2-i1} aligned')
    else:
        for k in range(max(i2-i1,j2-j1)):
            print(f'* {(a[i1+k] if i1+k<i2 else ""):44}| {b[j1+k] if j1+k<j2 else ""}'); c+=1
print(c,'lines')
