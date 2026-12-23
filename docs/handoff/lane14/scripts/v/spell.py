# turn a two-static property-table source into the spelled guard; usage: spell.py VA mode -> text
import re,sys,json
sys.path.insert(0,'/home/claude/v')
_a=sys.argv; sys.argv=[_a[0]]
import famgen as G
sys.argv=_a
from capstone import x86 as X
def split(s):
    o=[];d=0;c='';q=False
    for ch in s:
        if ch=='"': q=not q
        if not q:
            if ch in '({': d+=1
            if ch in ')}': d-=1
            if ch==',' and d==0: o.append(c.strip()); c=''; continue
        c+=ch
    if c.strip(): o.append(c.strip())
    return o
def info(va):
    s=G.img[G.off(va):G.off(va)+G.F[va]]; g=[];rg={};cx=None;ax=[]
    for i in G.md.disasm(s,va):
        if i.mnemonic=='lea' and '[rip' in i.op_str: rg[i.op_str.split(',')[0]]=i.address+i.size+i.operands[1].mem.disp; cx=rg.get('rcx')
        if i.mnemonic=='mov' and i.op_str.startswith('rcx, r'): rg['rcx']=rg.get(i.op_str.split(', ')[1],0); cx=rg['rcx']
        if i.mnemonic in('call','jmp') and i.operands[0].type==X.X86_OP_IMM:
            t=i.operands[0].imm
            if t==0x14156E2CC: g.append(cx)
            if t==0x14156E12C: ax.append(cx)
            if t==0x1406655A0: ob=cx
    st=[]
    for i in G.md.disasm(s,va):
        if i.mnemonic=='mov' and i.operands[0].type==X.X86_OP_MEM and i.operands[0].mem.base==X.X86_REG_RIP: st.append(i.address+i.size+i.operands[0].mem.disp)
        if i.mnemonic=='lea' and i.op_str.startswith('r9, [rip'): tab=i.address+i.size+i.operands[1].mem.disp
    return g,ax,ob,tab
def make(v,mode='asg',src=None):
    va=int(v,16); t=src or open(f'/home/claude/iblis-2r/work/{v}/candidate.cpp').read()
    g,ax,ob,tab=info(va); h=lambda a:'g_%016X'%a
    m=re.search(r'    static Property_\w+ s_aProperties\[\] = \{\n(.*?)\n    \};\n    static (\w+) s_tType\((.*?)\);\n(.*?)\}',t,re.S)
    rows=[split(r.strip().rstrip(',').strip()[1:-1]) for r in m[1].split('\n')]
    PT=re.search(r'static (Property_\w+) s_a',t)[1]; cls=m[2]; args=m[3].replace('s_aProperties',h(tab))
    pre=t[:t.index('// A property\'s kind')] if "// A property's kind" in t else t[:t.rindex('// 0x')]
    sig=re.search(r'\n(\S[^\n]*sub_%016X\(\))\n\{'%va,t)[1]
    pre=pre.replace('#include <intrin.h>\n','').replace('extern "C" void _ReadWriteBarrier();\n','')
    if 'struct Property_' not in pre: pre+=re.search(r'(?:// A property a[^\n]*\n)?struct PropertySize_.*?\n\};\nstruct Property_.*?\n\};\n',t,re.S)[0]
    pre=pre.replace('#pragma intrinsic(_ReadWriteBarrier)\n','')
    pre=pre.replace('long long sub_0000000140665A70(const void* pName);','void* sub_0000000140665A70(const char* szName);')
    pre=re.sub(r'\n    ~(?!EnumType_)\w+\(\)\n    \{\n.*?\n    \}','',pre,flags=re.S)
    args=re.sub(r'(?<!\w)sub_0000000140665A70\(','(long long)sub_0000000140665A70(',args)
    m1=args
    ext=''
    ext+='#include <new>\n' if '<new>' not in pre else ''
    d='''extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guards of two function-local statics, the table and the type, spelled out as the compiler writes them.
// The plain statics were tried and aren't equal: the compiler puts the table's leading constant rows in the image data, where
// the original stores them on the first call. With a helper that keeps those stores the bytes are still off, because the
// stores are scheduled in groups that start two instructions later than the original's. The footer stands in a namespace here,
// because under both plain names the compiler takes the block behind a guard for one that hardly ever runs and moves it to
// the end. The type's destructor runs from the function handed to atexit, DTOR, which only stands here by its
// address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
'''
    arr=cls.startswith('EnumType') or v in ('1404E4190',); os_='// The type object, under the name its recorded destructor gives it.\nstruct Object_1406657F0\n{\n    void sub_00000001406657F0();   // 0x00000001406657F0\n};\n' if arr else ''; od=f'Object_1406657F0 {h(ob)}' if arr else f'void* {h(ob)}'; oa='&'+h(ob)
    d=d.replace('DTOR',', '.join(f'0x{a:016X}' for a in ax))
    d+=''.join(f'void sub_{a:016X}();   // 0x{a:016X}\n' for a in ax)
    d+=f'\n// The name in the first row is a constant in the image data (blank in our copy, so not known); the rest is stored on the\n// first call, so the table is filled row by row here. The compiler starts an array this large at a multiple of 16.\ntypedef __declspec(align(16)) {PT} AlignedProperty;\nextern AlignedProperty {h(tab)}[];   // 0x{tab:016X}\n{os_}extern {od};   // 0x{ob:016X}\n'+''.join(f'extern int {h(a)};   // 0x{a:016X}\n' for a in g)
    F=['szName','nKind','nOffset','pType']; S=['nSize','nCountSize','nCountOffset']
    b=''; ind='            '
    seen=False
    R2=[[re.sub(r'RuntimeKind\((\w+), .*\)',r'\1',x) for x in r] for r in rows]
    if mode=='aggall':
        b=f'{ind}new ({h(tab)}) Property_1401F0850[{len(rows)}]{{\n'+''.join(f'{ind}    {{ {", ".join(r)} }},\n' for r in R2)+f'{ind}}};\n'; rows=[]
    for k,r in enumerate(rows):
        r=[re.sub(r'RuntimeKind\((\w+), .*\)',r'\1',x) for x in r]
        sz=split(r[4][1:-1]) or ['0','0','0']
        last=k==len(rows)-1
        if mode=='aggrow0' or 'agg' in mode and k or mode=='asgn' and last:
            b+=f'{ind}new (&{h(tab)}[{k}]) {PT}{{ {", ".join(r)} }};\n'; continue
        for f,x in zip(F,r):
            if k==0 and f=='szName': continue
            b+=f'{ind}{h(tab)}[{k}].{f} = {x};\n'
        if 'sz' in mode: b+=f'{ind}{h(tab)}[{k}].tSize = {r[4]};\n'
        elif 'blk' in mode: b+=f'{ind}{h(tab)}[{k}].tSize = Size_X{r[4]};\n'
        else:
            for f,x in zip(S,sz): b+=f'{ind}{h(tab)}[{k}].tSize.{f} = {x};\n'
    def gd(a,body): return f'''    if ({h(a)} > _Init_thread_epoch)
    {{
        _Init_thread_header(&{h(a)});
        if ({h(a)} == -1)
        {{
{body}            crt::_Init_thread_footer(&{h(a)});
        }}
    }}
'''
    rest=f'{ind}new ({oa}) {cls}({args});\n'+(f'{ind}atexit(sub_{ax[0]:016X});\n' if ax else '')
    ret=m[4].replace('&s_tType',f'({"" if "*" in sig else ""}{sig.split("*")[0]}*){oa}').rstrip()+'\n' if 'return' in m[4] else ''
    if len(g)==2: body=gd(g[0],b)+gd(g[1],rest)
    else: body=gd(g[0],b+rest)
    return ext+pre+d+f'\n// 0x{va:016X}\n{sig}\n{{\n{body}{ret}}}\n'
if __name__=='__main__': print(make(sys.argv[1],*(sys.argv[2:3])))
