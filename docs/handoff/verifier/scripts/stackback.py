# stackback.py CALLEE IDX : a stack argument (IDX >= 4): on every path back from each call site, the last write of its outgoing slot ([rsp+8*IDX] at the call) and whether another call lies between
# (then the slot belongs to that call). A write with no call between is a SET. Frame tracked from the prologue; rsp, rbp/r11-based operands followed.
import sys, json, collections; sys.path.insert(0,'/tmp/boardrepo/tools')
from common import *
import capstone
from capstone import x86
callee=int(sys.argv[1],16); off=8*int(sys.argv[2])
img=Image(settings()['image']); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); md.detail=True
F={int(r[0],16):r[1] for r in json.load(open('/tmp/boardrepo/build/functions.json'))['functions']}
import subprocess
def funcs():
    for f in F:
        c=img.read(f-BASE,F[f]) if F[f] else b''; k=0
        for op in (0xe8,0xe9):
            k=c.find(bytes([op]))
            while k!=-1 and k+5<=len(c):
                if f+k+5+int.from_bytes(c[k+1:k+5],'little',signed=True)==callee: yield f; k=-1; break
                k=c.find(bytes([op]),k+1)
            else: continue
            break
tot=collections.Counter()
for f in sorted(set(funcs())):
    L=list(md.disasm(img.read(f-BASE,F[f]),f)); ix={i.address:k for k,i in enumerate(L)}; pred=collections.defaultdict(list)
    for k,i in enumerate(L):
        j=i.mnemonic.startswith('j') and i.operands and i.operands[0].type==x86.X86_OP_IMM
        if j and i.operands[0].imm in ix: pred[ix[i.operands[0].imm]].append(k)
        if i.mnemonic not in('jmp','ret','int3') and k+1<len(L): pred[k+1].append(k)
    # frame registers from the prologue: value relative to rsp after it
    sp=0; fr={}
    for i in L[:40]:
        o=i.operands
        if i.mnemonic=='push': sp-=8
        elif i.mnemonic=='sub' and i.op_str.startswith('rsp,') and o[1].type==x86.X86_OP_IMM: sp-=o[1].imm; break
        elif i.mnemonic=='mov' and len(o)==2 and o[1].type==x86.X86_OP_REG and i.reg_name(o[1].reg)=='rsp': fr[i.reg_name(o[0].reg)]=sp
        elif i.mnemonic=='lea' and i.reg_name(o[1].mem.base)in('rsp','r11','rax') and not o[1].mem.index:
            b=i.reg_name(o[1].mem.base); fr[i.reg_name(o[0].reg)]=(sp if b=='rsp' else fr.get(b,0))+o[1].mem.disp
    final=sp; base={r:v-final for r,v in fr.items() if r in('rbp','r11')}
    if L[0].mnemonic=='mov' and False: pass
    for k0,i0 in enumerate(L):
        if i0.mnemonic not in('call','jmp') or not i0.operands or i0.operands[0].type!=x86.X86_OP_IMM or i0.operands[0].imm!=callee: continue
        seen=set(); st=[(p,False) for p in pred[k0]]; W=set(); entry=False
        while st:
            k,c=st.pop()
            if (k,c) in seen: continue
            seen.add((k,c)); i=L[k]
            if i.mnemonic=='call': continue_=True; c=True
            hit=False
            for n,o in enumerate(i.operands):
                if o.type==x86.X86_OP_MEM and o.mem.index==0 and i.mnemonic!='lea' and n==0 and i.mnemonic not in('cmp','test','call','push'):
                    b=i.reg_name(o.mem.base) if o.mem.base else ''; bv=0 if b=='rsp' else base.get(b)
                    if bv is not None and bv+o.mem.disp<off+8 and bv+o.mem.disp+o.size>off: W.add(('after a call' if c else 'SET','%x %s %s'%(i.address,i.mnemonic,i.op_str))); hit=True
            if c: hit=True      # past another call the slot was that call's
            if hit: continue
            if not pred[k]: entry=True
            st+=[(p,c) for p in pred[k]]
        s=[w for t,w in W if t=='SET']; tot['SET' if s else 'clean']+=1
        print('%x site %x %s'%(f,i0.address,'SET '+str(s) if s else 'clean'+(' (reaches entry)' if entry else '')))
print('%X arg %s'%(callee,sys.argv[2]),dict(tot))
