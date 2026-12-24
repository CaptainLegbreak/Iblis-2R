import itertools,sys; sys.path.insert(0,'/root/s/tx'); import i4
def two(s,V):
    """second destructor form: the pointer is read again for the freeing"""
    s=s.replace('''    __forceinline void Release()
''','''    __forceinline bool Drop() { return nRefs-- == 1; }
    __forceinline void Delete()
    {
        Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(this, 0);
        else
            sub_0000000140771F10(this, 0);
    }
    __forceinline void Release()
''',1)
    return s
NEWD='        if (p && p->Drop())\n            p->Delete();\n'; OLDD='        if (p)\n            p->Release();\n'
def fb():
    V='140F314C0'
    for k,s in i4.fb():
        s=two(s,V)
        s=s.replace('    __forceinline ~Ref_','    @X@\n    __forceinline ~Ref_') 
        yield k+'all',s.replace('    @X@\n','').replace(OLDD,NEWD)
        # only the empty one
        t=s.replace('    @X@\n','').replace('struct Loader_140F314C0\n','''struct Empty_140F314C0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Empty_140F314C0() : p(nullptr) {}
    __forceinline ~Empty_140F314C0()
    {
'''+NEWD+'''    }
};
struct Loader_140F314C0
''',1).replace('pOwner->tLoaded = Ref_140F314C0();','pOwner->tLoaded = (Ref_140F314C0&&)Empty_140F314C0();')
        yield k+'one',t
def e3():
    V='140772180'
    for k,s in i4.e3():
        s=s.replace('Joined_140772180(Ref_140772180((Ref_140772180&&)*sub_00000001407737E0((Ref_140772180*)&tRaw, "_pksi_")), *this)','Joined_140772180(Ref_140772180(Made_140772180().Set("_pksi_")), *this)').replace('    __forceinline Made_140772180(const char* szText)','    __forceinline Made_140772180() {}\n    __forceinline Ref_140772180&& Set(const char* szText) { return (Ref_140772180&&)*sub_00000001407737E0(this, szText); }\n    __forceinline Made_140772180(const char* szText)')
        yield k,s
        s=two(s,V)
        yield k+'all',s.replace(OLDD,NEWD)
        J='struct Joined_140772180 : Ref_140772180\n{\n'
        assert J in s
