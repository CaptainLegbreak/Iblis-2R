#!/usr/bin/env python3
"""Owner side: prove which arguments link-time code generation dropped (build/ltcg_proved_args.json).

  ltcg_prove.py        about ten minutes; rerun after a survey

For every function with direct call sites and every argument register: the function reads it on no path before writing it
(following its own calls and tail calls), it reads a later argument (so the parameter exists), and no direct call site
writes the register between the previous call or branch and the call. tools/ltcg.py --scan finds the same thing by counting
call sites, needs many of them, and never drops rcx; this looks at the callee too.
"""
import collections, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import *
import ltcg, capstone
from capstone import x86

img=Image(settings()['image']); fn=functions(); md=ltcg._md(); T={k: v for k, v in ltcg.table().items() if not v.get('proved')}
from functools import lru_cache
@lru_cache(maxsize=300)
def dis(v):
    try: return list(md.disasm(img.read(v-BASE,fn[va_key(v)]['size']),v))
    except Exception: return []
memo={}
def reads_first(v,p,depth=0):
    if (v,p) not in memo: memo[v,p]=_rf(v,p,depth)
    return memo[v,p]
def _rf(v,p,depth):
    """may the function at v read argument register p before writing it? (follows every path; a call or tail call may)"""
    L=dis(v)
    if not L: return True
    at={i.address:k for k,i in enumerate(L)}; todo=[0]; seen=set(); regs=ltcg.ARG_REGS[p]
    while todo:
        k=todo.pop()
        if k in seen: continue
        seen.add(k)
        if k>=len(L): return True
        i=L[k]
        if i.mnemonic=='xor' and len(i.operands)==2 and i.operands[0].type==x86.X86_OP_REG and i.operands[0].reg==i.operands[1].reg and i.operands[0].reg in regs: continue
        if ltcg._reads(i,regs): return True
        if i.group(capstone.CS_GRP_CALL):
            o=i.operands[0]
            if o.type==x86.X86_OP_IMM and va_key(o.imm) in fn and depth<4 and o.imm!=v:
                if p in T.get(o.imm,{}).get('dropped',[]): pass
                elif reads_first(o.imm,p,depth+1): return True
            elif o.type==x86.X86_OP_IMM and o.imm==v: pass
            else: return True
            continue      # clobbered by the call
        if ltcg._writes(i,regs): continue
        if i.group(capstone.CS_GRP_RET): continue
        if i.group(capstone.CS_GRP_JUMP):
            o=i.operands[0]
            if o.type!=x86.X86_OP_IMM: return True
            if o.imm in at: todo.append(at[o.imm])
            elif va_key(o.imm) in fn and depth<4:
                if reads_first(o.imm,p,depth+1): return True
            else: return True
            if i.mnemonic=='jmp': continue
        todo.append(k+1)
    return False
cg=json.load(open('build/callgraph.json'))['callees']; callers=collections.defaultdict(set)
for v,cs in cg.items():
    for c in cs: callers[int(c,16)].add(int(v,16))

out={}; part={}; some=0
for n,(c,vs) in enumerate(sorted(callers.items())):
    k=va_key(c)
    if k not in fn or fn[k]['state'] in('middleware','missing','protected') or fn[k]['size']>8000 or not dis(c): continue
    R=[reads_first(c,p) for p in range(4)]
    top=max([p for p in range(4) if R[p]] or [-1])
    miss=[p for p in range(top) if not R[p] and p not in T.get(c,{}).get('dropped',[])]
    if not miss: continue
    sites=0; sets=[0]*4
    for v in vs:
        L=dis(v); starts={i.operands[0].imm for i in L if i.group(capstone.CS_GRP_JUMP) and i.operands and i.operands[0].type==x86.X86_OP_IMM}
        for q,i in enumerate(L):
            if i.mnemonic in('call','jmp') and i.operands and i.operands[0].type==x86.X86_OP_IMM and i.operands[0].imm==c:
                sites+=1
                for p in miss: sets[p]+=ltcg.written_in_block(L,q,p) or ltcg.setups_before(L,q,p,starts) is not None
    ok=[p for p in miss if sites and not sets[p]]
    some+=len(miss)-len(ok)
    if sites and len(miss)>len(ok): part[k]=[p for p in miss if p not in ok]
    if ok: out[k]=dict(p=ok,sites=sites,reads=[p for p in range(4) if R[p]])
note = json.load(open(ltcg.PROVED))['note'] if os.path.exists(ltcg.PROVED) else ''
open(ltcg.PROVED, 'w').write(json.dumps(dict(note=note, callees={k: v['p'] for k, v in sorted(out.items())}, partial=dict(sorted(part.items()))), separators=(',', ':')).replace('"0x', '\n"0x'))
print(len(out), 'callees with a proved dropped argument;', some, 'arguments never read but set at some call site')
