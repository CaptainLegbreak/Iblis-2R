# chan.py VA...: channel requests with a third message field (from the solved 0x141109E60)
import subprocess,re,sys,os
os.chdir('/home/claude/iblis-2r')
for v in sys.argv[1:]:
    subprocess.run(['nport',v,'141109E60'],capture_output=True); p=f'work/{v}/candidate.cpp'; t=open(p).read()
    D=subprocess.run(['dis',v,'1300'],capture_output=True,text=True).stdout
    vt=re.search(r'lea rax, \[(1417\w{5})\]\n(?:.*\n){3,10}?\w+ call 0x140713320',D); m=re.search(r'call 0x140713320\n(?:.*\n){4,14}?\w+ call 0x(14\w{7})',D)
    if not vt:
        z=D[re.search(r'or dword \[rbp - 0x\w+\], 4\n',D).end():]
        vt=re.search(r'lea rcx, \[(1417\w{5})\]',z); m=re.search(r'mov rdx, r13\n(?:.*\n){1,2}?\w+ call 0x(14\w{7})',z); plain=1
    else: plain=0
    if not vt or not m: print(v,'no third message',bool(vt),bool(m)); continue
    vt=vt[1].upper(); cp=m[1].upper(); C='Third_'+v
    cls=f'''void sub_0000000140713320();   // 0x0000000140713320
struct ProtoString_1413B9650;
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000{vt}[];   // 0x0000000{vt}
struct {C}
{{
    void** pVtbl;                               // 0x00
    void* internal_metadata;                    // 0x08
    unsigned has_bits[1];                       // 0x10
    int nCachedSize;                            // 0x14
    ProtoString_1413B9650* f_18;                // 0x18
    void* f_20;                                 // 0x20
    int f_28;                                   // 0x28
    int f_2c;                                   // 0x2C
    int f_30;                                   // 0x30

    __forceinline {C}() : pVtbl((void**)g_0000000{vt}), internal_metadata(nullptr), f_20(nullptr), f_28(0), f_2c(0), f_30(0)
    {{
        sub_0000000140713320();
        has_bits[0] = 0;
        nCachedSize = 0;
        f_18 = g_0000000141DEAF58;
    }}
    NEWOP
    void CopyFrom(const {C}& from);   // 0x0000000{cp}
}};

'''
    if plain:
        a=cls.index('void sub_0000000140713320'); b=cls.index('extern void* g_'); cls=cls[:a]+cls[b:]
        cls=cls.replace('ProtoString_1413B9650* f_18;                //','void* f_18;                                 //').replace('    int f_30;                                   // 0x30\n','')
        k0=cls.index(', f_20(nullptr)'); k1=cls.index('    }\n',k0); cls=cls[:k0]+'''
    {
        has_bits[0] = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        f_20 = nullptr;
        f_28 = 0;
        f_2c = 0;
'''+cls[k1:]
        cls=cls.replace('    void CopyFrom(const %s& from);   // 0x0000000%s\n'%(C,cp),'''    void MergeFrom(const %s& from);   // 0x0000000%s
    void CopyFrom(const %s& from)
    {
        if (&from == this)
            return;
        ((IMessage_%s*)this)->Clear();
        MergeFrom(from);
    }
'''%(C,cp,C,v))
        if 'edx, 0x38' in z[:600]: cls=cls.replace('    int f_2c;                                   // 0x2C\n','    int f_2c;                                   // 0x2C\n    int nPad30;                                 // 0x30\n')
    i=re.search(r'struct (Message_\w+)\n\{(?:(?!\n\};)[\s\S])*? f_28;  ',t); R=i[1]; k=i.start()
    nop=re.search(r'static void\* operator new\([^\n]*',t); cls=cls.replace('    NEWOP\n','')
    t=t[:k]+cls+t[k:]
    t=re.sub(r'unsigned long long f_28; (\s*)// 0x28\n\n    __force',f'{C}* f_28;           // 0x28\n\n    __force',t,1).replace('        f_28 = 0;\n        memset','        f_28 = nullptr;\n        memset')
    t=t.replace('''    void set_28(unsigned long long n)
    {
        has_bits[0] |= 4;
        f_28 = n;
    }
''',f'''    {C}* mutable_28()
    {{
        has_bits[0] |= 4;
        if (f_28 == nullptr)
            f_28 = new {C};
        return f_28;
    }}
''')
    a='                ((IMessage_%s*)f_20)->DeletingDestructor(1);\n'%v; assert a in t; t=t.replace(a,a+'            if (f_28)\n                ((IMessage_%s*)f_28)->DeletingDestructor(1);\n'%v)
    t=t.replace('unsigned long long nValue, Function_14008F8C0&&',f'const {C}& tThird, Function_14008F8C0&&').replace('tRequest.set_28(nValue);','tRequest.mutable_28()->CopyFrom(tThird);')
    open(p,'w').write(t); print(v,vt,cp)
    print('\n'.join(l[:250] for l in subprocess.run(['mm',v],capture_output=True,text=True).stdout.split('\n')[1:3]))
