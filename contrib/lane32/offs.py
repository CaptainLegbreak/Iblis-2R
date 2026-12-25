# offs.py VA.. : lines of the diff that are the same but for a displacement or a number: put the original's number into work/VA/candidate.cpp
import re,sys,subprocess
def norm(t): return re.sub(r"0x[0-9a-f]+|\b\d+\b","#",t)
for v in sys.argv[1:]:
    p='work/%s/candidate.cpp'%v
    done=set()
    for it in range(5):
        subprocess.run(['python3','tools/match.py',v,'--scratch'],capture_output=True)
        d=subprocess.run(['python3','/root/s/cmp.py',v,'1'],capture_output=True,text=True).stdout.split('\n')
        L=[];R=[];pairs=[]
        def flush():
            for a,b in zip(L,R):
                if norm(a)==norm(b) and 'rip' not in a and '[rsp' not in a and '[rbp' not in a:
                    x=re.findall(r"0x[0-9a-f]+|\b\d+\b",a);y=re.findall(r"0x[0-9a-f]+|\b\d+\b",b)
                    pairs.extend((i,j) for i,j in zip(x,y) if i!=j and int(i,0)>8)
            L.clear();R.clear()
        for l in d:
            if l.startswith('@@'): flush(); continue
            if '|' in l:
                a,b=l.split('|',1); a=re.sub(r"^\s*[0-9a-f]+ ","",a).strip(); b=re.sub(r"^\s*[0-9a-f]+ ","",b).strip()
                if a: L.append(a)
                if b: R.append(b)
        flush()
        s=open(p).read(); o=s; ch=[]
        for i,j in pairs:
            if (i,j) in done: continue
            done.add((i,j)); a,b=int(i,0),int(j,0)
            n=0
            for f in ('0x%X','0x%03X','0x%x','0x%04X'):
                s,k=re.subn(re.escape(f%a)+r"(?![0-9A-Fa-f])",(f%b),s); n+=k
            if not n: s,n=re.subn(r"(?<![\w.])%d(?!\w)"%a,str(b),s)
            ch.append('%s>%s:%d'%(i,j,n))
        if s==o: break
        open(p,'w').write(s); print(v,' '.join(ch))
    r=subprocess.run(['python3','/root/s/fix.py','-c',v],capture_output=True,text=True).stdout.split('\n')
    print(v,[x for x in r if v in x][:1],(r[1] if len(r)>1 else '')[:200], next((l for l in d if l.startswith('ours')),''))
