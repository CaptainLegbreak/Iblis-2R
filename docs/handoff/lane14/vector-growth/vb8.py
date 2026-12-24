exec(open('/home/claude/s/vb6.py').read().split("MV='''")[0])
REFS='''extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchangeAdd16, _InterlockedCompareExchange)
// The counts of a shared object.
struct RefCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
// A shared reference; a copy of one whose object is gone is empty.
struct SharedRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef(const SharedRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedRef(SharedRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        t.pObject = nullptr;
        t.pRefCount = nullptr;
    }
    ~SharedRef();
};
struct Counted
{
    char _pad00[0xC4];
    long nRefs;    // 0xC4
};
// A counted pointer.
struct CountedRef
{
    Counted* p;

    CountedRef(const CountedRef& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    CountedRef(CountedRef&& t) : p(t.p) { t.p = nullptr; }
    ~CountedRef();
};
struct Shared16
{
    char _pad00[0x28];
    short nRefs;    // 0x28
};
struct SharedRef16
{
    Shared16* p;

    SharedRef16(const SharedRef16& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd16(&p->nRefs, 1);
    }
    SharedRef16(SharedRef16&& t) : p(t.p) { t.p = nullptr; }
    ~SharedRef16();
};
'''
if __name__=='__main__':
    A=set(sys.argv[1:])
    e('140561740','Record_140561740',opaque('Record_140561740',0xd8,copy='140557090',move='14050EF40',dtor=True),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='1405289C0')
    e('14058E370','Element_14058E540','''@0@
struct Element_14058E540
{
    Pair a, b, c;
    @1@
};
''',[['struct Pair { void* x; void* y; };','struct Pair { double x, y; };','struct Pair { unsigned long long a[2]; };','struct Pair { float x, y, z; float w; void* f() { return 0; } }; '],['','Element_14058E540() {} Element_14058E540(const Element_14058E540&) = default;']],Ps=['nnn'],arg='c',umove='inline',copyr='loop',change='14058E540')
    e('14059C5A0','Outer_14059C5A0',opaque('Outer_14059C5A0',0x6b0,copy='14059CB80',move='140533F00',dtor=False).replace('struct Outer_14059C5A0\n','struct alignas(16) Outer_14059C5A0\n'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='14059C2F0')
    e('1405A4C40','Entry_1405A4E50',REFS+'''struct Entry_1405A4E50
{
    CountedRef tOwner;   // 0x00
    int nFirst;          // 0x08
    int nSecond;         // 0x0C
    int nThird;          // 0x10
    @0@
};
''',[['','Entry_1405A4E50(const Entry_1405A4E50&) = default; Entry_1405A4E50(Entry_1405A4E50&&) = default; ~Entry_1405A4E50();']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='1405A4E50')
    e('1405CC280','Record_1405CCCD0',REFS.replace('    ~SharedRef();\n','').replace('    ~SharedRef16();\n','')+Fn('140533DF0').decl()+'''@0@
struct Record_1405CCCD0
{
    @1@
    void* pValue;             // 0x18
    SharedRef tObject;        // 0x20
    SharedRef16 tShared;      // 0x30

    Record_1405CCCD0(const Record_1405CCCD0&) = default;
    Record_1405CCCD0(Record_1405CCCD0&&) = default;
    ~Record_1405CCCD0() { sub_0000000140533DF0(reinterpret_cast<Owner_140533DF0*>(this)); }
};
''',[['struct Block { float x, y, z, w; };','struct Block { void* a; void* b; };','struct Block { float a[5]; };','struct Block { float a[4]; int b; };'],['Block tBlock; int nValue;','Block tBlock;']],Ps=['nnn'],arg='m',umove='1405CCCD0',copyr='loop',change='inline')
    e('1405CC4D0','Record_1405CCD50',REFS.replace('    ~CountedRef();\n','')+'''struct Resource_1405D3C30 { void Release(); };   // 0x00000001405D3C30
struct alignas(16) Transform { float a[@1@]; };
struct alignas(16) Record_1405CCD50
{
    bool bFlag;               // 0x00
    @2@
    CountedRef tOwner;        // 0xB0

    Record_1405CCD50(const Record_1405CCD50&) = default;
    Record_1405CCD50(Record_1405CCD50&&) = default;
    ~Record_1405CCD50()@0@
};
'''.replace('    ~CountedRef();\n',''),[[' { if (tOwner.p) reinterpret_cast<Resource_1405D3C30*>(tOwner.p)->Release(); }',' { Resource_1405D3C30* p = reinterpret_cast<Resource_1405D3C30*>(tOwner.p); if (p) p->Release(); }'],['28'],['Transform tFirst; struct alignas(16) Second { float a[12]; } tSecond;','char _pad01[0xF]; struct Body { float a[40]; } tBody;','struct alignas(16) Body { float a[40]; } tBody;']],Ps=PA,arg='m',umove='1405CCD50',copyr='loop',change='inline')
