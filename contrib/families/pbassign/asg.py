"""Reads a protobuf_AssignDesc function: the globals it stores, in order, and the fields of each reflection it makes."""
import sys,re,json,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import img
img.md.detail=True
X=img.capstone.x86
def cs(va):
    b=img.rd(va,400); return b[:b.index(0)].decode('latin1')
fsz=None
def size(va):
    global fsz
    if fsz is None: fsz={int(e[0],16):e[1] for e in json.load(open('build/functions.json'))['functions']}
    return fsz[va]
R64={}
def canon(md,r):
    n=md.reg_name(r); 
    m={'eax':'rax','ebx':'rbx','ecx':'rcx','edx':'rdx','esi':'rsi','edi':'rdi','ebp':'rbp','r8d':'r8','r9d':'r9'}
    return m.get(n,re.sub(r'^(r\d+)[dwb]$',r'\1',n))
def parse(va):
    n=size(va); I=list(img.md.disasm(img.rd(va,n),va)); md=img.md
    reg={}; ev=[]; news=[]; info={'calls':[]}
    for k,i in enumerate(I):
        o=i.operands; m=i.mnemonic
        def memkey(op):
            if op.mem.base==X.X86_REG_RIP: return ('g',i.address+i.size+op.mem.disp)
            b=canon(md,op.mem.base) if op.mem.base else None
            return ('m',reg.get(b,('r',b)),op.mem.disp)
        def val(op):
            if op.type==X.X86_OP_REG: return reg.get(canon(md,op.reg),('r',canon(md,op.reg)))
            if op.type==X.X86_OP_IMM: return ('i',op.imm)
            return memkey(op)
        if m=='mov' or m=='movabs':
            if o[0].type==X.X86_OP_REG: reg[canon(md,o[0].reg)]=val(o[1])
            else:
                d=memkey(o[0]); v=val(o[1])
                if d[0]=='g': ev.append((d[1],v,i.address-va))
                elif d[1][0]=='new': news[d[1][1]][d[2]]=v
        elif m=='lea':
            d=memkey(o[1]); reg[canon(md,o[0].reg)]=('a',d[1]) if d[0]=='g' else ('+',d[1],d[2])
        elif m=='add' and o[0].type==X.X86_OP_REG and o[1].type==X.X86_OP_IMM:
            r=canon(md,o[0].reg); reg[r]=('+',reg.get(r),o[1].imm)
        elif m=='xor' and o[0].type==X.X86_OP_REG and o[1].type==X.X86_OP_REG and o[0].reg==o[1].reg:
            r=canon(md,o[0].reg)
            if reg.get(r,('',))[0]!='new': reg[r]=('i',0)
        elif m=='call':
            if o[0].type==X.X86_OP_IMM:
                t=o[0].imm; info['calls'].append(t); reg['rax']=('call',t)
            elif o[0].type==X.X86_OP_MEM and o[0].mem.disp==8: news.append({'size':reg.get('rdx')}); reg['rax']=('new',len(news)-1)
            else: reg['rax']=('?',)
            for r in('rcx','rdx','r8','r9','r10','r11'): reg.pop(r,None)
    return I,ev,news,info
if __name__=='__main__':
    I,ev,news,info=parse(int(sys.argv[1],16))
    for g,v,a in ev: print('%x'%a,hex(g),str(v)[:150])
    for n in news: print({(hex(k) if isinstance(k,int) else k):v for k,v in n.items()})
