// iblis: std:c++17
#include <new>
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const String_140035890& t) { return assign(t.pData, t.nSize); }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct AllocatorRaw_141381B50;
struct AllocatorVtbl_141381B50
{
    void* pfnSlot0;
    void* (*pfnAlloc)(AllocatorRaw_141381B50* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorRaw_141381B50
{
    AllocatorVtbl_141381B50* pVtbl;
};
struct Map_140095090;
struct String_140095090;
struct String_140CA9E50;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) String_140095090* sub_0000000140095090(Map_140095090* pMap, const String_140CA9E50* pKey);   // 0x0000000140095090
struct Map_140095510;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
template <class T> inline void Swap_141381B50(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}
struct Map_141381B50
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_141381B50() : nBuckets(8) { nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
    ~Map_141381B50() { sub_0000000140095510(reinterpret_cast<Map_140095510*>(this)); }
    String_140035890& operator[](const String_140035890& tKey)
    {
        return *reinterpret_cast<String_140035890*>(sub_0000000140095090(reinterpret_cast<Map_140095090*>(this), reinterpret_cast<const String_140CA9E50*>(&tKey)));
    }
    void Swap(Map_141381B50& t)
    {
        Swap_141381B50(nBuckets, t.nBuckets);
        Swap_141381B50(ppBuckets, t.ppBuckets);
        Swap_141381B50(nCount, t.nCount);
        Swap_141381B50(fMaxLoad, t.fMaxLoad);
    }
};
struct Entry_141381B50
{
    char a00[0x38];
    const String_140035890* pName;          // 0x38
    const String_140035890* pValue;         // 0x40
};
struct EntryIterator_141381B50
{
    Entry_141381B50* const* pp;                     // 0x00

    EntryIterator_141381B50(Entry_141381B50* const* p) : pp(p) {}
    const Entry_141381B50& operator*() const { return **pp; }
    EntryIterator_141381B50& operator++() { ++pp; return *this; }
    bool operator!=(const EntryIterator_141381B50& t) const { return pp != t.pp; }
};
struct Entries_141381B50
{
    Entry_141381B50** ppItems;                      // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C

    int size() const { return nItems; }
    bool empty() const { return size() == 0; }
    EntryIterator_141381B50 begin() const { return ppItems; }
    EntryIterator_141381B50 end() const { return ppItems + nItems; }
};
struct D2Message141411C30Strc;
D2Message141411C30Strc* sub_0000000141411C30(D2Message141411C30Strc* pObject, const D2Message141411C30Strc* pFrom);   // 0x0000000141411C30
struct Message_141411CB0
{
    const void* pVtbl;                      // 0x00
    char tUnknown[0x28];                    // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    const String_140035890* pName;          // 0x38
    Entries_141381B50 tEntries;                     // 0x40
    int n50;                                // 0x50

    Message_141411CB0(const Message_141411CB0& t) { sub_0000000141411C30(reinterpret_cast<D2Message141411C30Strc*>(this), reinterpret_cast<const D2Message141411C30Strc*>(&t)); }
    ~Message_141411CB0();   // 0x0000000141411CB0
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct ITarget_141381B50
{
    virtual void Destroy(int nFlags);
};
extern const char g_0000000141717548[];   // 0x0000000141717548
// iblis: differs the others declare it as void*[], this function needs the members
extern const char g_00000001417FFFB8[];   // 0x00000001417FFFB8
// iblis: differs the others declare it as void*[], this function needs the members
struct Owner_141381B50;
struct Closure_141381B50
{
    Owner_141381B50* pOwner;                        // 0x00
    Message_141411CB0 tMessage;             // 0x08
};
struct ImplBase_141381B50
{
    const void* pVtbl;                      // 0x00

    ImplBase_141381B50() : pVtbl(g_0000000141717548) {}
};
struct Impl_141381B50 : ImplBase_141381B50
{
    Closure_141381B50 tClosure;                     // 0x08

    Impl_141381B50(const Closure_141381B50& t) : tClosure(t) { pVtbl = g_00000001417FFFB8; }
};
// Holds one type-erased object: bit 0 set means the slot holds a heap pointer, clear means the object lives in the
// slot itself; 1 alone is empty.
struct Payload_141381B50
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_141381B50(const Closure_141381B50& t)
    {
        nValue = 1;
        AllocatorRaw_141381B50* pAllocator = reinterpret_cast<AllocatorRaw_141381B50*>(sub_0000000140BB4BD0());
        void* (*pfnAlloc)(AllocatorRaw_141381B50*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
        void* pWhere = pfnAlloc(pAllocator, sizeof(Impl_141381B50), 16);
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl_141381B50(t);
    }
    ~Payload_141381B50()
    {
        ITarget_141381B50* pTarget = (*reinterpret_cast<const unsigned char*>(&nValue) & 1) ? reinterpret_cast<ITarget_141381B50*>(nValue & ~1ull) : reinterpret_cast<ITarget_141381B50*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
void sub_0000000141380350(Owner_141381B50* pOwner, const String_140035890* pName, Map_141381B50* pSettings, const Payload_141381B50& tDone);   // 0x0000000141380350
struct Owner_141381B50
{
    char a000[0x330];
    String_140035890 tName;                 // 0x330
    Map_141381B50 tSettings;                        // 0x358

    void Apply(const String_140035890* pName, Map_141381B50* pMap, const Payload_141381B50& tDone) { sub_0000000141380350(this, pName, pMap, tDone); }
};
struct Handler_141381B50
{
    Owner_141381B50* pOwner;                        // 0x00

    void operator()(const int* pStatus, const Message_141411CB0& tMessage);
};

// 0x0000000141381B50
void Handler_141381B50::operator()(const int* pStatus, const Message_141411CB0& tMessage)
{
    if (pStatus[0] != 0 || pStatus[1] != 0 || tMessage.tEntries.empty())
        return;
    Map_141381B50 tSettings;
    for (const Entry_141381B50& tEntry : tMessage.tEntries)
        tSettings[*tEntry.pName] = *tEntry.pValue;
    pOwner->tName = *tMessage.pName;
    pOwner->tSettings.Swap(tSettings);
    Owner_141381B50* const pTheOwner = pOwner;
    Payload_141381B50 tDone(Closure_141381B50{pTheOwner, tMessage});
    sub_0000000141380350(pTheOwner, tMessage.pName, &pOwner->tSettings, tDone);
}
