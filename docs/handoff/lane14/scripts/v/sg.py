# sg.py: turn `static const <int type> NAME = EXPR;` in a source into the written-out guard (index variable extern, no atexit)
import re,sys
_a=sys.argv; sys.argv=['x']; sys.path.insert(0,'/home/claude/v'); import famgen as G
from capstone import x86 as X
def addrs(va):
    s=G.img[G.off(va):G.off(va)+G.F[va]]; g=None; st=None; last=None
    for i in G.md.disasm(s,va):
        if i.mnemonic=='cmp' and '[rip' in i.op_str and g is None: g=i.address+i.size+i.operands[0].mem.disp
        if i.mnemonic=='mov' and i.operands[0].type==X.X86_OP_MEM and i.operands[0].mem.base==X.X86_REG_RIP: st=i.address+i.size+i.operands[0].mem.disp
    return g,st
DECL='''extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the block behind the guard isn't laid out and coloured as in the retail build. The footer stands in a namespace
// here, because under both plain names the compiler takes that block for one that hardly ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
'''
def conv(v,t):
    va=int(v,16); g,st=addrs(va)
    m=re.search(r'\n    static (?:const )?([\w ]+?) (s_\w+)\s*=\s*(.*?);\n',t,re.S) or re.search(r'\n    static (?:const )?([\w ]+?) (s_\w+)\((.*?)\);\n',t,re.S)
    ty,nm,ex=m[1],m[2],m[3]; G1='g_%016X'%g; I='g_%016X'%st
    body=f'''
    if ({G1} > _Init_thread_epoch)
    {{
        _Init_thread_header(&{G1});
        if ({G1} == -1)
        {{
            {I} = {ex};
            crt::_Init_thread_footer(&{G1});
        }}
    }}
'''
    r=t[:m.start()]+body+re.sub(r'\b%s\b'%nm,I,t[m.end():])
    k=[x.start() for x in re.finditer(r'\n// 0x%016X'%va,r)][-1]
    pre=r[:k]; 
    q=pre.rfind('\n\n'); 
    ext=DECL+f'extern int {G1};   // 0x{g:016X}\nextern {ty} {I};   // 0x{st:016X}\n'
    return pre[:q]+'\n\n'+ext+pre[q+1:]+r[k:]
if __name__=='__main__': print(conv(_a[1],open(_a[2]).read()))
