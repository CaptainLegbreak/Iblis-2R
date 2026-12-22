# fgen.py VA : UI factories (allocate from g_141A87F18, base constructor, stores) -> work/<VA>/F_<form>.cpp for several forms
import sys,re,os,json,struct
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); os.chdir(os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../..')))
from img import dis,rd
F={int(f[0],16):f[1] for f in json.load(open('build/functions.json'))['functions']}
R=json.load(open('build/registry.json'))['functions']
def parse(a):
    I=dis(a,F[a]); size=align=None; k=0
    for n,i in enumerate(I):
        m=re.match(r'(edx|r8d), (0x[0-9a-f]+|\d+)$',i.op_str)
        if i.mnemonic=='mov' and m:
            if m[1]=='edx': size=int(m[2],0)
            else: align=int(m[2],0)
        if i.mnemonic=='call' and i.op_str.startswith('0x'): base=int(i.op_str,16); k=n; break
    reg={}; st=[]; calls=[]; b64={'eax':'rax','ecx':'rcx','edx':'rdx','ax':'rax','cx':'rcx','al':'rax','cl':'rcx','dl':'rdx','dx':'rdx','edi':'rdi','esi':'rsi','r8d':'r8','dil':'rdi','di':'rdi','sil':'rsi','si':'rsi','r8':'r8','r9d':'r9'}
    W={'qword':8,'dword':4,'word':2,'byte':1,'xmmword':16}
    for i in I[k+1:]:
        o=i.op_str
        if i.mnemonic=='ret': break
        m=re.match(r'(\w+), (\w+)$',o)
        if i.mnemonic=='xor' and m and m[1]==m[2]: reg[b64.get(m[1],m[1])]=('c',0,i.address); continue
        if i.mnemonic in('xorps',) and m and m[1]==m[2]: reg[m[1]]=('c',0); continue
        if i.mnemonic=='lea':
            m=re.match(r'(\w+), \[rip ([+-]) (0x[0-9a-f]+)\]',o)
            if m: reg[m[1]]=('g',i.address+i.size+(1 if m[2]=='+' else -1)*int(m[3],16)); continue
            m=re.match(r'(\w+), \[rbx \+ (0x[0-9a-f]+)\]',o)
            if m: reg[m[1]]=('s',int(m[2],16)); continue
            m=re.match(r'(\w+), \[(\w+) ([+-]) (0x[0-9a-f]+|\d+)\]',o)
            if m and reg.get(m[2],('',))[0]=='c': reg[b64.get(m[1],m[1])]=('c',(reg[m[2]][1]+(1 if m[3]=='+' else -1)*int(m[4],0))&0xffffffff); continue
            return None,'lea '+o
        if i.mnemonic in('mov','movabs','movups','movdqu','movaps'):
            m=re.match(r'(\w+) ptr \[(\w+)(?: \+ (0x[0-9a-f]+|\d+))?\], (\S+)$',o)
            if m:
                w=W[m[1]]; off=int(m[3] or '0',0); rg=m[2]; src=m[4]
                if rg=='rbx': pass
                elif reg.get(rg,('',))[0]=='s': off+=reg[rg][1]
                else: return None,'store '+o
                if re.match(r'(0x)?[0-9a-f]+$',src) and (src.startswith('0x') or src.isdigit()): v=('c',int(src,0))
                else:
                    r=b64.get(src,src)
                    if r not in reg: return None,'src '+o
                    v=reg[r]
                st.append((off,w,v)); continue
            m=re.match(r'(\w+), (0x[0-9a-f]+|\d+)$',o)
            if m: reg[b64.get(m[1],m[1])]=('c',int(m[2],0)); continue
            m=re.match(r'(\w+), rbx$',o)
            if m: reg[m[1]]=('s',0); continue
            if re.match(r'r\w+, qword ptr \[rsp',o): continue
            m=re.match(r'(\w+), (\w+)$',o)
            if m and m[2] in reg: reg[m[1]]=reg[m[2]]; continue
            return None,'mov '+o
        if i.mnemonic in('add','pop','nop'): continue
        return None,i.mnemonic+' '+o
    return dict(size=size,align=align,base=base,st=st),None
if __name__=='__main__':
    for v in sys.argv[1:]:
        r,e=parse(int(v,16)); print(v,e or (hex(r['size']),r['align'],hex(r['base']),[(hex(a),w,(c[0],hex(c[1]),*c[2:])) for a,w,c in r['st']]))
