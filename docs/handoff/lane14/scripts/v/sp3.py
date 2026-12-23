import re,sys,os
sys.path.insert(0,'/home/claude/v')
from sg import DECL,addrs
L=DECL.replace("isn't laid out and coloured as in the retail build","isn't what the retail build has")
P='/home/claude/v/pto/'
def h(a): return '%016X'%a
def make(v,src,cls,obj,ax,pre='',ob_al=0,plainatexit=True,ret=None,const='constant'):
    va=int(v,16); g,_=addrs(va); t=src
    k=t.rindex('// 0x%016X'%va); head=t[:k].rstrip()+'\n'; sig=re.search(r'// 0x%016X\n([^\n{]+)'%va,t)[1].strip()
    why={'constant':"The plain static was tried and\n// isn't equal: its constructor only stores constants, so the compiler puts the finished object in the image data, where the original\n// stores them on the first call."}[const]
    d=f'''
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. {why}
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end.{f" The object's destructor runs from the function handed to atexit, 0x{h(ax)},{chr(10)}// which only stands here by its address and is matched as a function of its own." if ax else ''}
namespace crt
{{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}}
'''
    if ax:
        if 'atexit' not in head: d+='extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C\n'
        d+=f'void sub_{h(ax)}();   // 0x{h(ax)}\n'
    d+=(f'typedef __declspec(align({ob_al})) {cls} Aligned_{v};\nextern Aligned_{v} g_{h(obj)};   // 0x{h(obj)}\n' if ob_al else f'extern {cls} g_{h(obj)};   // 0x{h(obj)}\n')
    d+=f'extern int g_{h(g)};   // 0x{h(g)}\n'
    at=f'            atexit(sub_{h(ax)});\n' if ax else ''
    b=f'''
// 0x{h(va)}
{sig}
{{
    if (g_{h(g)} > _Init_thread_epoch)
    {{
        _Init_thread_header(&g_{h(g)});
        if (g_{h(g)} == -1)
        {{
            new (&g_{h(obj)}) {cls}();
{at}            crt::_Init_thread_footer(&g_{h(g)});
        }}
    }}
    return &g_{h(obj)};
}}
'''
    return ('' if '#include <new>' in head else '#include <new>\n')+head+d+b
def rd(v): return open(P+v+'.b.cpp').read()
S={}
a=rd('1406DB100'); a=re.sub(r'\n    ~\w+\(\)\n    \{.*?\n    \}\n','\n',a,flags=re.S)
for al in (0,16): S[('1406DB100',al)]=make('1406DB100',a,'Registry_1406DB100',0x1420648D0,0x1415B95D0,ob_al=al)
a=rd('1406DC3E0'); a=re.sub(r'\n    ~\w+\(\)\n    \{.*?\n    \}\n','\n',a,flags=re.S)
for al in (0,16): S[('1406DC3E0',al)]=make('1406DC3E0',a,'Registry_1406DC3E0',0x1420649C0,0x1415B9620,ob_al=al)
a=open('/home/claude/iblis-2r/queue/attempted/140544FD0/best.cpp').read(); a=re.sub(r'\n    ~\w+\(\)(?:\n    \{.*?\n    \}| \{[^\n]*\})\n','\n',a,flags=re.S).replace('#include <intrin.h>\n','').replace(' _ReadWriteBarrier(); ','')
for al in (0,16): S[('140544FD0',al)]=make('140544FD0',a,'Settings_140544FD0',0x141F96740,0x1415B48B0,ob_al=al)
for (v,al),t in S.items(): open(f'{P}{v}.s{al}.cpp','w').write(t)
