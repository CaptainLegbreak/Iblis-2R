exec(open('/home/claude/s/vb11.py').read().split("if __name__=='__main__':\n    e('140838900'")[0])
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
    e('14083A250','Object_1405B6F60',SA+REFS.replace('    ~CountedRef();\n','')+'''struct Object_1405B6F60
{
    String_1402A5050 tPath;    // 0x00
    int nValue;                // 0xB8
    bool bValue;               // 0xBC
    CountedRef tOwner;         // 0xC0
};
''',[['']],Ps=['nnn','nnt'],arg='m',eb=1,umove='14083B200',copyr='140835860',change='1408357D0')
    e('14083A980','Record_14083B110',REFS+'''struct Record_14083B110
{
    SharedRef tObject;    // 0x00
    int nValue;           // 0x10
    bool bFirst;          // 0x14
    bool bSecond;         // 0x15
};
''',[['']],Ps=PA,arg='m',umove='14083B110',copyr='loop',change='inline',drange='1405B7050')
    M=Fn('14059E590')
    e('14083ABA0','Object_14059E590_',M.decl()+arr('','')+'''struct Block { float a[20]; };
struct alignas(16) Object_14059E590_
{
    Block tBlock;                     // 0x00
    InPlaceArray<void*, 1> tItems;    // 0x50
    void* pValue;                     // 0x70
    bool bFirst;                      // 0x78
    bool bSecond;                     // 0x79
    Object_14059E590_(const Object_14059E590_&) = default;
    Object_14059E590_(Object_14059E590_&& tOther);
    ~Object_14059E590_();
};
''',[NO]*7+[BEST]+D3,Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='1405B6E30',construct=('14059E590','m',2))
    e('14083AEB0','Record_14083B190',REFS.replace('    ~CountedRef();\n','')+'''struct Resource_14091C340 { void Release(); };   // 0x000000014091C340
struct Vector3 { float x, y, z; };
struct Record_14083B190
{
    CountedRef tOwner;    // 0x00
    Vector3 tValue;       // 0x08
    int nFirst;           // 0x14
    int nSecond;          // 0x18
%s    ~Record_14083B190() { if (tOwner.p) reinterpret_cast<Resource_14091C340*>(tOwner.p)->Release(); }
};
'''%cm('Record_14083B190'),[['']],Ps=PA,arg='m',umove='14083B190',copyr='loop',change='inline')
    e('1408BF190','Object_1405B6FD0',REFS.replace('    ~CountedRef();\n','')+WEAK+IAF+STR.split('    ~Inner')[0]+'''};
struct Object_1405B6FD0
{
    int nValue;               // 0x00
    Inner_14051EDB0 tName;    // 0x08
    WeakRef tOwner;           // 0x60
%s    ~Object_1405B6FD0();
};
'''%cm('Object_1405B6FD0'),[['']],Ps=['nnn'],arg='m',umove='1408C19A0',copyr='loop',change='inline',drange='1405B6FD0')
    e('1408BF550','Inner_14051EDB0',IAF+STR,[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
