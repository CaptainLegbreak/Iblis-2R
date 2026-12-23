# newfn2.py : who reaches each added function, and does it look like a function of its own (no live-in register or stack slot that isn't an argument)
import sys,json,re,struct
sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
from capstone import x86
from collections import defaultdict,Counter
img=Image(settings()['image']); B=0x140000000
R=json.load(open('/tmp/boardrepo/build/functions.json')); st={int(r[0],16):r for r in R['functions']}
new={int(r[0],16):r for r in json.load(open('/tmp/new189.json'))}; res={int(k,16):v for k,v in json.load(open('/tmp/new189_out.json')).items()}
allf=dict(st); allf.update(new); ref=defaultdict(list)
frag=[(int(f[0],16),f[1],int(f[2],16)) for f in R['fragments']]
items=[(v,r[1],v) for v,r in allf.items()]+[(a,n,o) for a,n,o in frag]
from bisect import bisect_right
S=set(new)|{0x1400712F1,0x1400ED7B7}
for v,n,o in items:
    c=img.read(v-B,n)
    for k in range(len(c)-4):
        b=c[k]
        if b in(0xe8,0xe9): t=v+k+5+struct.unpack_from('<i',c,k+1)[0]; kind='call' if b==0xe8 else 'jmp'
        elif b==0x0f and k+6<=len(c) and 0x80<=c[k+1]<=0x8f: t=v+k+6+struct.unpack_from('<i',c,k+2)[0]; kind='jcc'
        else: continue
        if t in S: ref[t].append((kind,v+k,o))
# pointers and rip-relative lea
full=img.read(0x1000,0x1415A6000-0x140001000); lea=defaultdict(int)
for m in re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]',full):
    p=m.start(); t=0x140001000+p+7+struct.unpack_from('<i',full,p+3)[0]
    if t in S: lea[t]+=1
md=capstone.Cs(3,8); md.detail=True
G=lambda r:{'e':'r'}.get(r[0],r[0])
def fam(n):
    n=re.sub(r'^(r\d+)[dwb]$',r'\1',n)
    m={'al':'rax','ah':'rax','ax':'rax','eax':'rax','bl':'rbx','bh':'rbx','bx':'rbx','ebx':'rbx','cl':'rcx','ch':'rcx','cx':'rcx','ecx':'rcx','dl':'rdx','dh':'rdx','dx':'rdx','edx':'rdx','sil':'rsi','si':'rsi','esi':'rsi','dil':'rdi','di':'rdi','edi':'rdi','bpl':'rbp','bp':'rbp','ebp':'rbp','spl':'rsp','esp':'rsp','sp':'rsp'}
    return re.sub(r'^[yz]mm','xmm',m.get(n,n))
OK={'rcx','rdx','r8','r9','rsp','xmm0','xmm1','xmm2','xmm3','rflags','rip','eip','mxcsr','eflags'}
cnt=Counter()
for v,r in sorted(new.items()):
    n=r[1]; wr=set(); live=[]; pushed=0
    for i in md.disasm(img.read(v-B,n),v):      # straight line, first block until an unconditional exit
        rr,ww=i.regs_access(); rr={fam(i.reg_name(x)) for x in rr}; ww={fam(i.reg_name(x)) for x in ww}
        if i.mnemonic=='push': rr-={fam(i.op_str)}
        if re.match(r'(xor|sub|pxor|xorps|vxorps|sbb)',i.mnemonic) and len(i.operands)>1 and i.operands[0].type==1 and i.operands[-1].type==1 and i.operands[-1].reg==i.operands[-2].reg: rr=set()
        if i.mnemonic.startswith('mov') and i.op_str.startswith('qword ptr [rsp') or i.op_str.startswith('xmmword ptr [rsp'): rr-={'rbx','rsi','rdi','rbp','r12','r13','r14','r15','xmm6','xmm7','xmm8','xmm9','xmm10','xmm11','xmm12','xmm13','xmm14','xmm15'}
        for q in rr-wr-OK: live.append('%x %s %s'%(i.address,i.mnemonic,i.op_str)+' <'+q)
        wr|=ww
        if i.mnemonic in('ret','jmp'): break
    kinds=Counter(k for k,_,_ in ref[v]); own={o for _,_,o in ref[v]}; states=Counter(allf[o][2] for o in own if o in allf)
    f=[]
    if not kinds: f.append('NO DIRECT REF lea=%d'%lea[v])
    if not kinds.get('call') and len(own)<=1: f.append('one jumper only: %s %s'%(dict(kinds),['%x(%d)'%(o,allf[o][1]) for o in own]))
    if set(states)&{'middleware','protected','missing'}: f.append('caller states %s'%dict(states))
    if live: f.append('live-in: '+'; '.join(live[:3]))
    cnt['ok' if not f else 'look']+=1
    if f: print('%x'%v,n,f)
print(cnt)
for d in(0x1400712F1,0x1400ED7B7): print('%x'%d,ref[d][:5],lea[d],[(hex(a),r[1]) for a,r in st.items() if a<d<a+r[1]])
