exec(open('/home/claude/s/vb11.py').read().split("if __name__=='__main__':\n    e('1407C7740'")[0])
STR=STR.replace('// A string','// A string',1)
WEAK='''struct WeakRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    WeakRef(const WeakRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    WeakRef(WeakRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pRefCount = nullptr; }
};
'''
IAF='struct IAllocator_415AEB00\n{\n    virtual void Slot0();\n    virtual void Slot1();\n    virtual void Slot2();\n    virtual void Slot3();\n    virtual void Free(void* pMemory);\n};\n'
if __name__=='__main__':
    e('1407C9090','Object_140548490',SA+REFS.replace('    ~CountedRef();\n','')+'''struct Object_140548490
{
    String_14025D300 tPath;    // 0x00
    int nValue;                // 0xB8
    bool bValue;               // 0xBC
    CountedRef tOwner;         // 0xC0
};
''',[['']],Ps=['nnn','nnt'],arg='m',eb=1,umove='1407CA040',copyr='1407C46A0',change='1407C4610')
    e('1407C97C0','Record_1407C9F50',REFS+'''struct Record_1407C9F50
{
    SharedRef tObject;    // 0x00
    int nValue;           // 0x10
    bool bFirst;          // 0x14
    bool bSecond;         // 0x15
};
''',[['']],Ps=PA,arg='m',umove='1407C9F50',copyr='loop',change='inline',drange='140548580')
    M=Fn('14052FC60')
    e('1407C99E0','Object_14052FC60_',M.decl()+arr('','')+'''struct Block { float a[20]; };
struct alignas(16) Object_14052FC60_
{
    Block tBlock;                     // 0x00
    InPlaceArray<void*, 1> tItems;    // 0x50
    void* pValue;                     // 0x70
    bool bFirst;                      // 0x78
    bool bSecond;                     // 0x79
    Object_14052FC60_(const Object_14052FC60_&) = default;
    Object_14052FC60_(Object_14052FC60_&& tOther);
    ~Object_14052FC60_();
};
''',[NO]*7+[BEST]+D3,Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='140548360',construct=('14052FC60','m',2))
    e('1407C9CF0','Record_1407C9FD0',REFS.replace('    ~CountedRef();\n','')+'''struct Resource_1408AAD30 { void Release(); };   // 0x00000001408AAD30
struct Vector3 { float x, y, z; };
struct Record_1407C9FD0
{
    CountedRef tOwner;    // 0x00
    Vector3 tValue;       // 0x08
    int nFirst;           // 0x14
    int nSecond;          // 0x18
%s    ~Record_1407C9FD0() { if (tOwner.p) reinterpret_cast<Resource_1408AAD30*>(tOwner.p)->Release(); }
};
'''%cm('Record_1407C9FD0'),[['']],Ps=PA,arg='m',umove='1407C9FD0',copyr='loop',change='inline')
    e('14084DC90','Object_140548500',REFS.replace('    ~CountedRef();\n','')+WEAK+IAF+STR.split('    ~Inner')[0]+'''};
struct Object_140548500
{
    int nValue;               // 0x00
    Inner_1404B0A80 tName;    // 0x08
    WeakRef tOwner;           // 0x60
%s    ~Object_140548500();
};
'''%cm('Object_140548500'),[['']],Ps=['nnn'],arg='m',umove='1408504A0',copyr='loop',change='inline',drange='140548500')
    e('14084E050','Inner_1404B0A80',IAF+STR,[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
