"""know.py: a function's disassembly with what the solved sources already know about each callee and global.

  python3 contrib/know.py [--index] <VA> [<VA>...]

After the code (calls and data as short VAs, jump tables listed) comes one line for each callee: its size, its definition or most
used declaration in queue/matched and queue/submitted, the argument registers LTCG dropped (reviewed table), and
PROVED-NOT-REVIEWED for those only the scan knows, so a source is not written against one that submit.py refuses. The small
types of the declaration follow. A global gets its declaration, its string, or the functions its first slots point to.
The index of declarations is kept in the temp folder; --index builds it again after a pull. Written by 2r-qssz, 2026-12-22.
"""
import sys, os, json, pickle, re, tempfile, collections
ROOT=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0,ROOT+'/tools'); import common; from capstone import *
CACHE=os.path.join(tempfile.gettempdir(),'iblis2r_know.pkl')
def index():
    D=collections.defaultdict(collections.Counter); W={}; DEF={}
    for q in ('matched','submitted'):
        for v in os.listdir(ROOT+'/queue/'+q):
            p=f'{ROOT}/queue/{q}/{v}/candidate.cpp'
            if not os.path.exists(p): continue
            L=open(p,errors='replace').read().split('\n')
            for i,l in enumerate(L):
                m=re.search(r'//\s*0x0*(14[0-9A-Fa-f]{7})\b',l)
                if not m: continue
                a=m[1].upper(); d=l[:m.start()].strip()
                if d:
                    D[a][d]+=1; W.setdefault((a,d),v)
                elif i+1<len(L):
                    j=i+1; s=L[j]
                    while s.strip().startswith('//') and j+1<len(L): j+=1; s=L[j]
                    while not re.search(r'[{;)]\s*(noexcept|const)?\s*[{;]?$',s) and j+1<len(L) and j<i+6: j+=1; s+=' '+L[j].strip()
                    if a==v.upper() or a.endswith(v.upper()): DEF[a]=(s.strip(),v)
                    else: D[a][s.strip()]+=1; W.setdefault((a,s.strip()),v)
    pickle.dump((dict(D),W,DEF),open(CACHE,'wb')); print('indexed %d declared, %d defined'%(len(D),len(DEF)),file=sys.stderr)
if '--index' in sys.argv or not os.path.exists(CACHE): index()
R=ROOT+'/'; st=common.settings(); img=common.Image(st['image']) if 'image' in st else common.Image(); B=0x140000000
FF=json.load(open(R+'build/functions.json'))['functions']; F={int(x[0],16):x[1] for x in FF}; NM={int(x[0],16):x[3] for x in FF if len(x)>3 and x[3]}
D,W,DEF=pickle.load(open(CACHE,'rb')); L=json.load(open(R+'build/ltcg_dropped_args.json'))['callees']; L={k.upper()[-9:]:x['dropped'] for k,x in L.items()}
P=json.load(open(R+'build/ltcg_proved_args.json')); P=P.get('callees',P); P={k.upper()[-9:]:x for k,x in P.items()}; sh=set()
def struct(t,v):
    for q in ('matched','submitted'):
        p=f'{R}queue/{q}/{v}/candidate.cpp'
        if os.path.exists(p):
            s=open(p,errors='replace').read(); m=re.search(r'^(struct|class|union) '+re.escape(t)+r'\b[^;{]*\{.*?^\};',s,re.S|re.M) or re.search(r'^struct '+re.escape(t)+r'\b.*?\};?$',s,re.M)
            return m[0] if m else ''
    return ''
def vt(x):
    q=[int.from_bytes(x[i:i+8],'little')-0x7FF76C4C0000+B for i in range(0,40,8)]
    return ' '.join('%X'%i if B<=i<B+0x2400000 else x[j*8:j*8+8].hex(' ',4) for j,i in enumerate(q)) if any(B<=i<B+0x2400000 for i in q) else x[:16].hex(' ',4)
for v in [x for x in sys.argv[1:] if x!="--index"]:
    a=int(v,16); n=F[a]; print('==',v,n); refs=[]
    for i in Cs(CS_ARCH_X86,CS_MODE_64).disasm(img.read(a-B,n),a):
        o=i.op_str; m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',o)
        if m: t=i.address+i.size+int(m[1]+m[2],16); o=o.replace(m[0],'[%X]'%t); refs.append(t)
        if i.mnemonic[0]=='j' or i.mnemonic=='call':
            if re.match(r'0x[0-9a-f]+$',o):
                t=int(o,16)
                if a<=t<a+n: o='%03x'%(t-a)
                else: refs.append(t); o='%X'%t
        jt=re.match(r'(e\w\w), dword ptr \[r\w+ \+ (r\w+)\*4 \+ (0x[0-9a-f]{5,})\]$',o)
        if jt:
            q=int(jt[3],16)
            if a-B<=q<a-B+n+64:
                T=[int.from_bytes(img.read(q+4*k,4),'little')-(a-B) for k in range(64)]; TT=[]
                for z in T:
                    if not 0<=z<n: break
                    TT.append('%03x'%z)
                o+='   ; table '+' '.join(TT)
        o=re.sub(r'\b([dq]?word|byte|xmmword) ptr ',lambda m:{'dword':'d','qword':'q','word':'w','byte':'b','xmmword':'x'}[m[1]],o)
        print(' %03x %s %s'%(i.address-a,i.mnemonic,o))
    for t in dict.fromkeys(refs):
        k='%X'%t
        if t in F:
            if k in sh: continue
            sh.add(k)
            if k in DEF: d,w=DEF[k]; f='DEF'
            elif k in D: d=D[k].most_common(1)[0][0]; w=W[(k,d)]; f='decl x%d'%D[k][d]
            else: print('-',k,F[t],NM.get(t,''),'UNKNOWN','drop',L.get(k)); continue
            print('-',k,F[t],f,d,'| drop',L.get(k) if k in L else '-', 'PROVED-NOT-REVIEWED %s'%P[k] if k in P and k not in L else '')
            for ty in dict.fromkeys(re.findall(r'\b([A-Z]\w+_14[0-9A-F]{7}|[A-Z]\w+)\b(?=[&* ])',d)):
                if ty in sh: continue
                x=struct(ty,w)
                if x and x.count('\n')<14: sh.add(ty); print('    '+x.replace('\n','\n    '))
        else:
            try: x=img.read(t-B,40) or b''
            except Exception: x=b''
            if t==B: continue
            q=D.get(k); s=x.split(b'\0')[0]
            print('-',k,'data',(q.most_common(1)[0][0] if q else ''),repr(s) if len(s)>1 and all(31<c<127 for c in s) else vt(x))
