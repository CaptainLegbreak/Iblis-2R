import sys,importlib.util,re
sys.argv=['x']
src=open('/home/claude/gen/svcgen.py').read().split("M=open(")[0]
exec(src)
Q='/home/claude/iblis-2r/queue/matched/'
B=open('/home/claude/iblis-2r/work/1412C13B0/b14.cpp').read()
C=open(Q+'141104340/candidate.cpp').read()
def make(v,serv,fns,vt,regs,cpp):
    name,n,h,meth,L=svc.gen(v,{}); N=st(name); assert len(N)==n
    t=B.replace(re.search(r'methods of (\S+) on',B)[1],N).replace('00000001417F5C28[61]',f'0000000{name}[{n+1}]').replace('00000001417F5C28','0000000'+name)
    i=t.index('// 0x00000001412C13B0\n'); head=t[:i].replace('1412C13B0',v)
    b=f'''// Registers the listener on the channel with this id (inlined in the function below).
__forceinline void Register_{v}(unsigned int nChannel)
{{
    Service_{v} tService;
    tService.nHash = 0x{h:08X};
    Param2_140069E00 tLength = {{ g_0000000{name}[0] ? sizeof(g_0000000{name}) - 1 : 0 }};
    sub_0000000140069E00((String_140035890*)&tService.tName, g_0000000{name}, tLength);
    tService.tMethods.Reserve({len(meth)});
'''
    for ln,s,idn,op,key in meth:
        S=st(s); assert len(S)==ln
        b+=f'    tService.tMethods.Set({int(key,0)}, Value_141271720("{S}", {ln}, 0x{idn:016X}ull, {int(op,0)}));\n'
    b+=f'    g_0000000141EBC5B8.pSink->AddListener(nChannel, 0x{h:08X}, tService);\n}}\n\n'
    f=C[C.index('struct FunctionImplBase'):C.index('// Removes the handler')].replace('141104340',v)
    f=re.sub(r'extern void\* g_000000014171B3A8.*\n','',f)
    f=re.sub(r'unsigned long long\* sub_000000014008F8C0.*\n','',f)
    a=f.index('    __forceinline Function_%s(Function_%s&&'%(v,v)); e=f.index('    __forceinline ~Function_'); f=f[:a]+f[e:]
    f=f.replace('0000000'+re.search(r'g_0000000(\w+)\[\];   // 0x\w+\nstruct Impl',f)[1],'0000000'+vt)
    pro=''.join(f'void sub_0000000{x}();   // 0x0000000{x}\n' for x in fns)+f'void sub_0000000{serv}(unsigned int nChannel);   // 0x0000000{serv}\n'
    calls=''
    for x,r in zip(fns,regs):
        pro+=f'struct Function_{r};\nvoid sub_0000000{r}(int nChannel, const Function_{r}& tCallback);   // 0x0000000{r}\n'
        calls+=f'    sub_0000000{r}(nChannel, (const Function_{r}&)(const Function_{v}&)Function_{v}(g_0000000{vt}, &sub_0000000{x}, this));\n'
    o=f'''
struct Owner_{v}
{{
    void sub_0000000{v}(unsigned int nChannel);
}};

// 0x0000000{v}
void Owner_{v}::sub_0000000{v}(unsigned int nChannel)
{{
    Register_{v}(nChannel);
    sub_0000000{serv}(nChannel);
{calls}}}
'''
    s='// iblis: std:c++17\n'+head.replace('// Registers the methods of','// Registers the methods of',1)
    new='typedef unsigned long long size_t;\n[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }\n\n'
    k=s.index('struct IAllocator_415AEB00'); s=s[:k]+new+s[k:]
    s=s.replace(' on a channel.',' on a channel, then the callbacks for its messages.',1)
    svc.w(v,'c0',s+f+pro+'\n'+b+o.lstrip('\n'))
make('1410F8460','1412B09B0',['1410F91A0','1410F9220'],'14178E370',['141228470','141228630'],0)
make('141123690','1412B8C70',['1411240D0','141124230'],'1417BD8A0',['14125E2A0','14125E460'],0)
