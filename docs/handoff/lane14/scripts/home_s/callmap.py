# builds /home/claude/callmap.pkl : callee -> [caller VA]
import sys,struct,os,pickle
sys.argv=['x','x']; exec(open('/home/claude/s/patsearch.py').read().split("P=re.compile")[0])
S=set(F); R={}
for va,sz in F.items():
    o=off(va)
    if o is None: continue
    s=img[o:o+sz]
    for i in range(len(s)-4):
        if s[i] in(0xe8,0xe9):
            t=va+i+5+struct.unpack_from('<i',s,i+1)[0]
            if t in S: R.setdefault(t,set()).add(va)
pickle.dump((R,dict(F)),open('/home/claude/callmap.pkl','wb')); print(len(R))
