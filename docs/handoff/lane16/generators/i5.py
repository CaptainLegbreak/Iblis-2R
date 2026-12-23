import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i4
def two(s,V):
    """second destructor form: the pointer is read again for the freeing"""
    s=s.replace('''    __forceinline void Release()
''','''    __forceinline bool Drop() { return nRefs-- == 1; }
    __forceinline void Delete()
    {
        Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(this, 0);
        else
            sub_00000001407E3030(this, 0);
    }
    __forceinline void Release()
''',1)
    return s
NEWD='        if (p && p->Drop())\n            p->Delete();\n'; OLDD='        if (p)\n            p->Release();\n'
def fb():
    V='140FB57F0'
    for k,s in i4.fb():
        s=two(s,V)
        s=s.replace('    __forceinline ~Ref_','    @X@\n    __forceinline ~Ref_') 
        yield k+'all',s.replace('    @X@\n','').replace(OLDD,NEWD)
        # only the empty one
        t=s.replace('    @X@\n','').replace('struct Loader_140FB57F0\n','''struct Empty_140FB57F0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Empty_140FB57F0() : p(nullptr) {}
    __forceinline ~Empty_140FB57F0()
    {
'''+NEWD+'''    }
};
struct Loader_140FB57F0
''',1).replace('pOwner->tLoaded = Ref_140FB57F0();','pOwner->tLoaded = (Ref_140FB57F0&&)Empty_140FB57F0();')
        yield k+'one',t
def e3():
    V='1407E32A0'
    for k,s in i4.e3():
        s=s.replace('Joined_1407E32A0(Ref_1407E32A0((Ref_1407E32A0&&)*sub_00000001407E4900((Ref_1407E32A0*)&tRaw, "_pksi_")), *this)','Joined_1407E32A0(Ref_1407E32A0(Made_1407E32A0().Set("_pksi_")), *this)').replace('    __forceinline Made_1407E32A0(const char* szText)','    __forceinline Made_1407E32A0() {}\n    __forceinline Ref_1407E32A0&& Set(const char* szText) { return (Ref_1407E32A0&&)*sub_00000001407E4900(this, szText); }\n    __forceinline Made_1407E32A0(const char* szText)')
        yield k,s
        s=two(s,V)
        yield k+'all',s.replace(OLDD,NEWD)
        J='struct Joined_1407E32A0 : Ref_1407E32A0\n{\n'
        assert J in s
