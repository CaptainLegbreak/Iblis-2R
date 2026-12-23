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
    e('1405D02F0','Record_1405D02F0',opaque('Record_1405D02F0',0xd8,copy='1405C5C40',move='14057D950',dtor=True),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='1405972F0')
    e('1405FD1B0','Element_1405FD380','''@0@
struct Element_1405FD380
{
    Pair a, b, c;
    @1@
};
''',[['struct Pair { void* x; void* y; };','struct Pair { double x, y; };','struct Pair { unsigned long long a[2]; };','struct Pair { float x, y, z; float w; void* f() { return 0; } }; '],['','Element_1405FD380() {} Element_1405FD380(const Element_1405FD380&) = default;']],Ps=['nnn'],arg='c',umove='inline',copyr='loop',change='1405FD380')
    e('14060B450','Outer_14060B450',opaque('Outer_14060B450',0x6b0,copy='14060BAC0',move='1405A2830',dtor=False).replace('struct Outer_14060B450\n','struct alignas(16) Outer_14060B450\n'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='14060B1A0')
    e('140613C30','Entry_140613E40',REFS+'''struct Entry_140613E40
{
    CountedRef tOwner;   // 0x00
    int nFirst;          // 0x08
    int nSecond;         // 0x0C
    int nThird;          // 0x10
    @0@
};
''',[['','Entry_140613E40(const Entry_140613E40&) = default; Entry_140613E40(Entry_140613E40&&) = default; ~Entry_140613E40();']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='140613E40')
    e('14063BBF0','Record_14063C640',REFS.replace('    ~SharedRef();\n','').replace('    ~SharedRef16();\n','')+Fn('1405A2720').decl()+'''@0@
struct Record_14063C640
{
    @1@
    void* pValue;             // 0x18
    SharedRef tObject;        // 0x20
    SharedRef16 tShared;      // 0x30

    Record_14063C640(const Record_14063C640&) = default;
    Record_14063C640(Record_14063C640&&) = default;
    ~Record_14063C640() { sub_00000001405A2720(reinterpret_cast<Owner_1405A2720*>(this)); }
};
''',[['struct Block { float x, y, z, w; };','struct Block { void* a; void* b; };','struct Block { float a[5]; };','struct Block { float a[4]; int b; };'],['Block tBlock; int nValue;','Block tBlock;']],Ps=['nnn'],arg='m',umove='14063C640',copyr='loop',change='inline')
    e('14063BE40','Record_14063C6C0',REFS.replace('    ~CountedRef();\n','')+'''struct Resource_1406435A0 { void Release(); };   // 0x00000001406435A0
struct alignas(16) Transform { float a[@1@]; };
struct alignas(16) Record_14063C6C0
{
    bool bFlag;               // 0x00
    @2@
    CountedRef tOwner;        // 0xB0

    Record_14063C6C0(const Record_14063C6C0&) = default;
    Record_14063C6C0(Record_14063C6C0&&) = default;
    ~Record_14063C6C0()@0@
};
'''.replace('    ~CountedRef();\n',''),[[' { if (tOwner.p) reinterpret_cast<Resource_1406435A0*>(tOwner.p)->Release(); }',' { Resource_1406435A0* p = reinterpret_cast<Resource_1406435A0*>(tOwner.p); if (p) p->Release(); }'],['28'],['Transform tFirst; struct alignas(16) Second { float a[12]; } tSecond;','char _pad01[0xF]; struct Body { float a[40]; } tBody;','struct alignas(16) Body { float a[40]; } tBody;']],Ps=PA,arg='m',umove='14063C6C0',copyr='loop',change='inline')
