import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i2,lib
def gen():
    S=dict(i2.gen())
    C='static_cast<Loaded_1410551C0*>(tLoaded.p)->aContents'
    HP='''__forceinline const void* Contents_1410551C0(const Ref_1410551C0& t) { return t.p ? static_cast<const Loaded_1410551C0*>(t.p)->aContents : nullptr; }
__forceinline const void* Contents2_1410551C0(const Ref_1410551C0& t) { const Loaded_1410551C0* p = static_cast<const Loaded_1410551C0*>(t.p); return p->aContents; }
__forceinline Loaded_1410551C0* Get_1410551C0(const Ref_1410551C0& t) { return static_cast<Loaded_1410551C0*>(t.p); }
struct Base1_1410551C0 : Shared_00000001405A5060 {};
struct Base2_1410551C0 { int a; };
struct Both_1410551C0 : Base1_1410551C0, Base2_1410551C0 {};
'''
    for k in S:
        if k[1]=='0' : continue
        s=S[k].replace('struct Reader_1410551C0\n',HP+'struct Reader_1410551C0\n',1)
        for ci,c in enumerate((C,'Contents_1410551C0(tLoaded)','Contents2_1410551C0(tLoaded)','(const char*)tLoaded.p + 0x10','static_cast<Base2_1410551C0*>(static_cast<Both_1410551C0*>(tLoaded.p))','Get_1410551C0(tLoaded)->aContents')):
            t=s.replace(C,c)
            yield k+str(ci)+'a',t
            yield k+str(ci)+'b',t.replace('if (tLoaded.p)','if (tLoaded.p != nullptr)').replace('    Ref_1410551C0 tLoaded = pLoader->Load(Whole_1410551C0(tPath), 0, true);\n','    Ref_1410551C0 tLoaded(pLoader->Load(Whole_1410551C0(tPath), 0, true));\n    const Loaded_1410551C0* pLoaded = static_cast<const Loaded_1410551C0*>(tLoaded.p);\n').replace('if (tLoaded.p','if (pLoaded').replace(c,'pLoaded->aContents')
            yield k+str(ci)+'c',t.replace('pReader->Read(','(*pReader).Read(')
