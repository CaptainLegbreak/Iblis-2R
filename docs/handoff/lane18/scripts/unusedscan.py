"""callees whose verified source has a parameter it never uses, not yet in the dropped-args table; site counts from the image"""
import sys,struct,re,json,glob,collections; sys.path.insert(0,'/home/claude/iblis-2r/tools'); import common,capstone,os
from workqueue import *
os.chdir('/home/claude/iblis-2r')
T={int(k,16):v['dropped'] for k,v in json.load(open('build/ltcg_dropped_args.json'))['callees'].items()}
P=json.load(open('build/ltcg_proved_args.json')); P=P.get('callees',P); PT={int(k,16) for k in P if k.startswith('0x')}
F=common.functions(); st=queue_state(); cand={}
for d in glob.glob('queue/matched/*')+glob.glob('queue/submitted/*'):
    v=d.split('/')[-1]; fs=glob.glob(d+'/*.cpp')
    if not fs: continue
    s=open(fs[0],errors='replace').read()
    m=re.search(r'// 0x0*%s[^\n]*\n((?:[^\n;{]|\n)*?)\(([^{;]*?)\)\s*(const)?\s*(?:noexcept)?\s*\{'%v,s,re.I)
    if not m: continue
    args=[a.strip() for a in m[2].split(',')] if m[2].strip() not in('','void') else []
    if not args or '(' in m[2] or '<' in m[2]: continue
    i=m.end(); dep=1; j=i
    while j<len(s) and dep: dep+=(s[j]=='{')-(s[j]=='}'); j+=1
    body=re.sub(r'//[^\n]*','',s[i:j]); member='::' in m[1].split()[-1] if m[1].split() else False
    stat=re.search(r'static[^;\n]*%s'%v,s,re.I)
    un=[]
    for k,a in enumerate(args):
        if a=='...': break
        n=re.search(r'(\w+)\s*(\[[^\]]*\])?$',re.sub(r'=.*','',a))
        nm=n[1] if n else ''
        named=bool(re.search(r'[\s*&]%s\s*(\[|$)'%re.escape(nm),a)) and nm not in('int','char','long','short','float','double','bool','unsigned','const','void')
        if not named or not re.search(r'\b%s\b'%re.escape(nm),body): un.append((k+(1 if member and not stat else 0),a))
    big=bool(re.match(r'\s*(struct|class)?\s*\w+\s+',m[1]))
    if un: cand[int(v,16)]=un
print(len(cand),'verified functions with an unused parameter',file=sys.stderr)
cand={k:[u for u in v if u[0] not in T.get(k,[])] for k,v in cand.items()}; cand={k:v for k,v in cand.items() if v}
sites=collections.defaultdict(list); pe=common.Image('/home/claude/image/d2r95032.pe'); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
R={}
for g,l in (('rcx','ecx cx cl'),('rdx','edx dx dl'),('r8','r8d r8w r8b'),('r9','r9d r9w r9b')):
    for q in [g]+l.split(): R[q]=g
for k,v in F.items():
    a=int(k,16); b=pe.read(a-0x140000000,v['size'])
    hit=[i for i in range(len(b)-4) if b[i] in(0xE8,0xE9) and a+i+5+struct.unpack_from('<i',b,i+1)[0] in cand]
    if not hit: continue
    L=list(md.disasm(b,a)); ent={'rcx','rdx','r8','r9'}
    for n,x in enumerate(L):
        if x.mnemonic in('call','jmp') and x.op_str.startswith('0x') and int(x.op_str,16) in cand:
            w=set(); stop=False
            for y in reversed(L[max(0,n-60):n]):
                if y.mnemonic=='call': stop=True; break
                r=y.op_str.split(',')[0]
                if y.mnemonic=='sub' and r=='rsp': stop='pro'; break
                if y.mnemonic in('cmp','test','push'): continue
                m=re.match(r'\w+ ptr \[rsp \+ (0x[0-9a-f]+)\]$',r)
                if m: w.add(int(m[1],16))
                if r in R: w.add(R[r])
                if y.mnemonic.startswith('mov') and r.startswith('xmm'): w.add('x'+r[3:])
            live=stop!=True   # reaches the entry: registers may still hold the caller's own arguments
            sites[int(x.op_str,16)].append((a,w,live,st.get(k,('open',))[0],v['state']))
for c,us in sorted(cand.items()):
    S=sites.get(c)
    if not S: continue
    for k,a in us:
        slot=['rcx','rdx','r8','r9'][k] if k<4 else 0x20+8*(k-4)
        fl=k<4 and re.match(r'(const )?(float|double)\b',a) and '*' not in a
        se=sum((slot in w) or bool(fl and 'x%d'%k in w) for _,w,_,_,_ in S); lv=sum(l for *_,l,_,_ in [(0,)+s[1:] for s in S]) if 0 else sum(1 for s in S if s[2] and slot not in s[1])
        op=[x for x in S if x[3] not in('matched','submitted') and x[4] not in('middleware','protected','missing')]
        if se==0 or (len(S)>10 and se*8<len(S)): print('%X arg %d "%s" sites %d set %d maybe-passthrough %d open callers %d: %s'%(c,k,a,len(S),se,lv,len(op),' '.join('%X'%x[0] for x in op[:8])))
