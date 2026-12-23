"""argcheck.py : near misses whose only extra lines set an argument the image doesn't set: names callee and argument, and whether any call site sets it or the callee reads it"""
import sys,os,json,glob,re,difflib; sys.path.insert(0,'/home/claude/scripts'); os.chdir('/home/claude/iblis-2r'); sys.path.insert(0,'tools')
import mt; from common import *; import capstone
F=functions(); CG=json.load(open('build/callgraph.json')); T=json.load(open('build/ltcg_dropped_args.json'))['callees']
R=['cx','dx','r8','r9']
def argof(l):
    m=re.match(r'(mov|xor|lea|movzx|movsxd?|movss|movaps|xorps) (d?w?q?x?\[rsp \+ (0x[0-9a-f]+)\]|\w+)',l)
    if not m: return None
    if m[3]: 
        k=(int(m[3],16)-0x20)//8; return 4+k if k>=0 else None
    r=m[2]
    for i,x in enumerate(({'rcx','ecx','cx','cl'},{'rdx','edx','dx','dl'},{'r8','r8d','r8w','r8b'},{'r9','r9d','r9w','r9b'})):
        if r in x: return i
    return None

import ltcg, collections
from capstone import x86
md=ltcg._md(); IM=mt.img(); INV=collections.defaultdict(list)
for c,L in CG['callees'].items():
    for t in L: INV[t].append(c)
_d={}
def dis(v):
    if v not in _d:
        try: _d[v]=list(md.disasm(IM.read(int(v,16)-BASE,F[v]['size']),int(v,16)))
        except Exception: _d[v]=[]
    return _d[v]
TT={int(k,16):v for k,v in T.items()}
memo={}
def reads_first(v,p):
    if p>3: return stack_read(v,p)
    k=(v,p)
    if k not in memo: memo[k]=_rf(v,p,0)
    return memo[k]
def _rf(v,p,depth):
    L=dis(v)
    if not L: return True
    at={i.address:k for k,i in enumerate(L)}; todo=[0]; seen=set(); regs=ltcg.ARG_REGS[p]
    while todo:
        k=todo.pop()
        if k in seen: continue
        seen.add(k)
        if k>=len(L): return True
        i=L[k]
        if i.mnemonic=='xor' and len(i.operands)==2 and i.operands[0].type==x86.X86_OP_REG and i.operands[1].type==x86.X86_OP_REG and i.operands[0].reg==i.operands[1].reg and i.operands[0].reg in regs: continue
        if ltcg._reads(i,regs): return True
        if i.group(capstone.CS_GRP_CALL):
            o=i.operands[0]
            if o.type==x86.X86_OP_IMM and va_key(o.imm) in F and depth<4 and va_key(o.imm)!=v:
                if p in TT.get(o.imm,{}).get('dropped',[]): pass
                elif _rf(va_key(o.imm),p,depth+1): return True
            elif o.type==x86.X86_OP_IMM and va_key(o.imm)==v: pass
            else: return True
            continue
        if ltcg._writes(i,regs): continue
        if i.group(capstone.CS_GRP_RET): continue
        if i.group(capstone.CS_GRP_JUMP):
            o=i.operands[0]
            if o.type!=x86.X86_OP_IMM: return True
            if o.imm in at: todo.append(at[o.imm])
            elif va_key(o.imm) in F and depth<4:
                if _rf(va_key(o.imm),p,depth+1): return True
            else: return True
            if i.mnemonic=='jmp': continue
        todo.append(k+1)
    return False
def stack_read(v,p):
    """does the function load its stack argument p anywhere (before a store to it in address order)? bases rsp, rbp, r11 followed through the prologue"""
    L=dis(v); d=0; base={}
    slot=8+8*p; w=False
    for n,i in enumerate(L):
        m=i.mnemonic; o=i.op_str
        if n<40:
            if m=='push': d+=8; continue
            if m=='sub' and o.startswith('rsp, 0x'): d+=int(o[5:],16); continue
            if m=='mov' and o in('r11, rsp','rbp, rsp','rax, rsp','rbx, rsp'): base[o[:3]]=d; continue
            g=re.match(r'(rbp|rbx|r11|rax), \[rsp( [+-] 0x[0-9a-f]+)?\]$',o)
            if m=='lea' and g: base[g[1]]=d-int((g[2] or '0').replace(' ',''),16); continue
        for g in re.finditer(r'\[(rsp|rbp|r11|rbx|rax)( [+-] 0x[0-9a-f]+)?\]',o):
            if g[1]!='rsp' and g[1] not in base: continue
            off=int((g[2] or '0').replace(' ',''),16)-(d if g[1]=='rsp' else base[g[1]])
            if off==slot:
                if m=='lea': return 'address taken'
                if o.split(',')[0].endswith(g[0]) and m.startswith('mov'): w=True
                elif not w: return True
    return False
def setby(L,k,p):
    if p<4: return ltcg.written_in_block(L,k,p)
    q='[rsp + 0x%x]'%(0x20+8*(p-4))
    for j in range(k-1,max(-1,k-40),-1):
        i=L[j]
        if i.mnemonic in('call','ret'): return False
        if i.mnemonic.startswith('mov') and i.op_str.split(',')[0].endswith(q): return True
    return False
def check(t,p):
    st=[0,0]; ex=[]
    for c in INV.get(t,[]):
        L=dis(c)
        for k,i in enumerate(L):
            if i.mnemonic in('call','jmp') and i.op_str=='0x%x'%int(t,16):
                st[0]+=1
                if setby(L,k,p): st[1]+=1; ex.append(hex(i.address))
    return st,ex[:3]
if __name__=='__main__':
    lo,hi=int(sys.argv[1]),int(sys.argv[2]); out={}
    for r in sorted((r for f in glob.glob('/tmp/dk?.jsonl') for r in map(json.loads,open(f))),key=lambda r:(r[3],r[1])):
        v,sz,D,c=r
        if not lo<=c<=hi: continue
        va='0x'+v.zfill(16)
        if (F.get(va) or {}).get('state') in('middleware','protected','missing') or any(os.path.exists(f'queue/{q}/{v}') for q in('matched','submitted')) or os.path.exists(f'queue/claimed/{v}.json'): continue
        pl=[l[1:] for l in D if l[0]=='+' and 'nop' not in l and l!='+lea rdx, [G]']; mi=[l[1:] for l in D if l[0]=='-' and 'nop' not in l]
        ex=[l for l in pl if argof(l) is not None and l not in mi]
        if not ex or len(mi)>=len(pl): continue
        src=f'queue/attempted/{v}/best.cpp'; 
        import shutil,glob as g
        o=[f'work/scan{k}/{v}.cpp' for k in range(4) if os.path.exists(f'work/scan{k}/{v}.obj')]
        if not o: continue
        try: A=mt.imgdis(va); a=mt.norm(A,base=int(va,16)); b=mt.norm(mt.ourdis(o[0],va))
        except Exception: continue
        need=set()
        for tag,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
            if tag=='equal' or tag=='delete': continue
            for l in b[j1:j2]:
                p=argof(l)
                if p is None or l in mi or l=='lea rdx, [G]': continue
                k=next((q for q in range(i1,len(A)) if A[q].mnemonic=='call' or (A[q].mnemonic=='jmp' and int(A[q].op_str,16) not in range(int(va,16),int(va,16)+F[va]['size']) if A[q].op_str.startswith('0x') else False)),None)
                if k is None or not A[k].op_str.startswith('0x'): continue
                need.add(('0x%016X'%int(A[k].op_str,16),p))
        for t,p in sorted(need):
            if (t,p) not in out:
                have=p in (T.get(t,{}).get('dropped') or []); st,e=check(t,p); out[t,p]=(have,st,e,reads_first(t,p))
            print(v,sz,c,'needs',t[-9:],'arg',p,'in table' if out[t,p][0] else '','sites %d set %d'%tuple(out[t,p][1]),out[t,p][2],'callee reads first:',out[t,p][3],flush=True)
