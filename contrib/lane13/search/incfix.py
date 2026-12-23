# incfix.py VA... : permok.cpp INCONSISTENT -> try renames until EQUAL; prints what is left
import sys,re,subprocess,json
R='/home/claude/iblis-2r'
reg=json.load(open(R+'/build/registry.json'))
for v in sys.argv[1:]:
    p=f'{R}/work/{v}/permok.cpp'; s=open(p).read(); r=''
    for _ in range(12):
        open(p,'w').write(s)
        r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',p],capture_output=True,text=True,cwd=R).stdout; r=re.sub(r'^\(scratch.*\n','',r)
        if 'INCONSISTENT' not in r[:200]: break
        ch=False
        for m in re.finditer(r': (0x[0-9A-F]{16}) is ([\w:~]+) in the verified tree; declare it under that name',r):
            a,n=m[1],m[2]; tail=n.split('::')[-1]
            l=re.search(r'(?m)^(.*?)\s*// %s'%a,s,re.I)
            if not l: continue
            ids=re.search(r'([A-Za-z_~]\w*)\s*(?:\([^()]*(?:\([^()]*\)[^()]*)*\)[^;]*|\[[^\]]*\]\s*)?(?:= [^;]+)?;\s*$',l[1])
            if not ids or ids[1]==tail: continue
            s2=re.sub(r'\b%s\b'%re.escape(ids[1]),tail,s)
            if s2!=s: s=s2; ch=True
        m=re.search(r'global (\w+) is declared (.+?) here but (.+?) by its decl',r)
        if not ch and m and m[2].endswith('*') and m[3].endswith('*'):
            x=re.findall(r'\w+',m[2])[-1]; y=re.findall(r'\w+',m[3])[-1]
            if x!=y and x not in('char','void','int') and not re.search(r'\b%s\b'%y,s): s=re.sub(r'\b%s\b'%x,y,s); ch=True
        if not ch:
            m=re.search(r'function (\S+) is declared (.+?) here but (.+?) by its',r)
            if m:
                k=re.search(r'(?m)^[^\n]*\b%s\s*\([^\n]*// (0x[0-9A-Fa-f]+)'%re.escape(m[1].split('::')[-1]),s)
                if k:
                    e=reg['functions'].get('0x%016X'%int(k[1],16)); import protofix
                    s2=protofix.fix(s,m[1],k[1],e['text']) if e and e.get('text') and '::' not in e['name'] else None
                    if s2 and s2!=s: s=s2; ch=True
        if not ch: break
    if r.startswith('EQUAL'): open('/root/s/incok.jsonl','a').write(json.dumps(dict(va=v,res='EQUAL inc'))+'\n')
    print(v,re.sub(r'\s+',' ',r)[:700]); print()
