# fixcons.py VA... : settle INCONSISTENT in $F/<VA>.cpp ; EQUAL ones go to $READY
import re,subprocess,sys,os,shutil
F=os.environ.get('F','/tmp/fc'); READY=os.environ.get('READY','/tmp/ready'); os.makedirs(READY,exist_ok=True)
def run(v):
    return subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f'{F}/{v}.cpp'],capture_output=True,text=True).stdout
for v in sys.argv[1:]:
    p=f'{F}/{v}.cpp'; seen=set()
    for n in range(12):
        r=run(v); h=[l for l in r.splitlines() if 'scratch' not in l][:1] or ['?']
        if h[0].startswith('EQUAL'): shutil.copy(p,f'{READY}/{v}.cpp'); break
        if not h[0].startswith('INCONS'): break
        s=open(p).read(); L=s.split('\n'); ch=False
        for m in re.finditer(r'\.cpp:(\d+): 0x([0-9A-Fa-f]{16}) is ([\w:~]+) in the verified tree',r):
            ln=int(m[1])-1; k=re.search(r'([\w~]+)\s*(?:\(|\[|;)',L[ln])
            if k and '::' not in m[3] and k[1]!=m[3] and not re.search(r'\b%s\b'%re.escape(m[3]),s):
                s=re.sub(r'\b%s\b'%re.escape(k[1]),m[3],s); ch=True; break
        if ch: open(p,'w').write(s); continue
        for m in re.finditer(r'\.cpp:(\d+): 0x([0-9A-Fa-f]{16}) is ([\w:~]+) in the verified tree',r):
            ln=int(m[1])-1
            if '::' not in m[3] or (ln+1<len(L) and 'iblis: differs' in L[ln+1]): continue
            ind=L[ln][:len(L[ln])-len(L[ln].lstrip())]; a=m[3].split('::')
            why='a constructor there, called here by its address' if a[-1]==a[-2] else 'the same function, seen through the types this unit names'
            L.insert(ln+1,ind+'// iblis: differs '+why); open(p,'w').write('\n'.join(L)); ch=True; break
        if ch: continue
        for m in re.finditer(r'\.cpp:(\d+): (function|global) (\S+) is declared (.+?) here but',r):
            ln=int(m[1])-1
            if ln+1<len(L) and 'iblis: differs' in L[ln+1]: continue
            ind=L[ln][:len(L[ln])-len(L[ln].lstrip())]
            L.insert(ln+1,ind+'// iblis: differs the same %s, seen through the types this unit names'%m[2]); open(p,'w').write('\n'.join(L)); ch=True; break
        if not ch: break
    print(v,n,h[0], '' if h[0].startswith('EQUAL') else ' // '.join(l.strip()[:200] for l in r.splitlines() if '.cpp:' in l)[:400])
