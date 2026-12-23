# fin.py VA template {"i":k,..} out.cpp : drop fillers that aren't needed, prefer the one-turn loop, label them
import sys,os,re,json
va,tp,ch,out=sys.argv[1:5]; ch={int(k):int(v) for k,v in eval(ch).items()}
sys.argv=['fv.py',va,tp,'1']
code=open('/home/claude/l15/fv.py').read().split("if os.environ.get('HC')")[0].replace("'/tmp/fv/%X'%va","'/tmp/fin/%X'%va").replace("lim=float(os.environ.get('T','55'))","lim=1e9")
exec(code)
def sc(c): 
    r=one(tuple(c.get(i,0) for i in range(len(alts)))); return r[0] if r else -1
q=sc(ch); print('start',q)
for i in list(ch):
    c={k:v for k,v in ch.items() if k!=i}
    if sc(c)>=q-1e-9: ch=c
for i in list(ch):
    for k in (1,2):
        if k<ch[i] and sc({**ch,i:k})>=q-1e-9: ch[i]=k; break
print(ch,sc(ch))
s=fix[0]
for i in range(len(alts)):
    a=alts[i][ch.get(i,0)]
    if ch.get(i,0) and ('nOnce' in a or 'nTwo' in a or 'CountText' in a):
        ind=re.match(r'\s*',a)[0]; a=ind+'// non-original, no code: an empty loop. With it the compiler orders the operands or registers as the original.\n'+a
    s+=a+fix[i+1]
if 'CountText(' in s and s.count('CountText(')==1: s=re.sub(r'__forceinline void CountText\(.*?\n\}\n\n','',s,flags=re.S)
open(out,'w').write(s)
