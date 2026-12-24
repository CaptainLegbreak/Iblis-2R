// iblis: std:c++17
#include <new>
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct AllocatorRaw_1412F3300;
struct AllocatorVtbl_1412F3300
{
    void* pfnSlot0;
    void* (*pfnAlloc)(AllocatorRaw_1412F3300* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
struct AllocatorRaw_1412F3300
{
    AllocatorVtbl_1412F3300* pVtbl;
};
struct Map_1400844F0;
struct String_1400844F0;
struct String_140C2E2D0;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) String_1400844F0* sub_00000001400844F0(Map_1400844F0* pMap, const String_140C2E2D0* pKey);   // 0x00000001400844F0
struct Map_140084B00;
// noalias (non-original): the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
template <class T> inline void Swap_1412F3300(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}
struct Map_1412F3300
{
    unsigned long long nBuckets;            // 0x00
    void* ppBuckets;                        // 0x08
    unsigned long long nCount;              // 0x10
    float fMaxLoad;                         // 0x18

    Map_1412F3300() : nBuckets(8) { nCount = 0; ppBuckets = nullptr; fMaxLoad = 1.0f; }
    ~Map_1412F3300() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); }
    String_1400357E0& operator[](const String_1400357E0& tKey)
    {
        return *reinterpret_cast<String_1400357E0*>(sub_00000001400844F0(reinterpret_cast<Map_1400844F0*>(this), reinterpret_cast<const String_140C2E2D0*>(&tKey)));
    }
    void Swap(Map_1412F3300& t)
    {
        Swap_1412F3300(nBuckets, t.nBuckets);
        Swap_1412F3300(ppBuckets, t.ppBuckets);
        Swap_1412F3300(nCount, t.nCount);
        Swap_1412F3300(fMaxLoad, t.fMaxLoad);
    }
};
struct Entry_1412F3300
{
    char a00[0x38];
    const String_1400357E0* pName;          // 0x38
    const String_1400357E0* pValue;         // 0x40
};
struct EntryIterator_1412F3300
{
    Entry_1412F3300* const* pp;                     // 0x00

    EntryIterator_1412F3300(Entry_1412F3300* const* p) : pp(p) {}
    const Entry_1412F3300& operator*() const { return **pp; }
    EntryIterator_1412F3300& operator++() { ++pp; return *this; }
    bool operator!=(const EntryIterator_1412F3300& t) const { return pp != t.pp; }
};
struct Entries_1412F3300
{
    Entry_1412F3300** ppItems;                      // 0x00
    int nItems;                             // 0x08
    int nReserved;                          // 0x0C

    int size() const { return nItems; }
    bool empty() const { return size() == 0; }
    EntryIterator_1412F3300 begin() const { return ppItems; }
    EntryIterator_1412F3300 end() const { return ppItems + nItems; }
};
struct D2Message141411C30Strc;
D2Message141411C30Strc* sub_0000000141382E10(D2Message141411C30Strc* pObject, const D2Message141411C30Strc* pFrom);   // 0x0000000141382E10
struct Message_141382E90
{
    const void* pVtbl;                      // 0x00
    char tUnknown[0x28];                    // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    const String_1400357E0* pName;          // 0x38
    Entries_1412F3300 tEntries;                     // 0x40
    int n50;                                // 0x50

    Message_141382E90(const Message_141382E90& t) { sub_0000000141382E10(reinterpret_cast<D2Message141411C30Strc*>(this), reinterpret_cast<const D2Message141411C30Strc*>(&t)); }
    ~Message_141382E90();   // 0x0000000141382E90
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct ITarget_1412F3300
{
    virtual void Destroy(int nFlags);
};
extern const char g_000000014162B7F8[];   // 0x000000014162B7F8
// iblis: differs the others declare it as void*[], this function needs the members
extern const char g_0000000141713660[];   // 0x0000000141713660
// iblis: differs the others declare it as void*[], this function needs the members
struct Owner_1412F3300;
struct Closure_1412F3300
{
    Owner_1412F3300* pOwner;                        // 0x00
    Message_141382E90 tMessage;             // 0x08
};
struct ImplBase_1412F3300
{
    const void* pVtbl;                      // 0x00

    ImplBase_1412F3300() : pVtbl(g_000000014162B7F8) {}
};
struct Impl_1412F3300 : ImplBase_1412F3300
{
    Closure_1412F3300 tClosure;                     // 0x08

    Impl_1412F3300(const Closure_1412F3300& t) : tClosure(t) { pVtbl = g_0000000141713660; }
};
// Holds one type-erased object: bit 0 set means the slot holds a heap pointer, clear means the object lives in the
// slot itself; 1 alone is empty.
struct Payload_1412F3300
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F3300(const Closure_1412F3300& t)
    {
        nValue = 1;
        AllocatorRaw_1412F3300* pAllocator = reinterpret_cast<AllocatorRaw_1412F3300*>(sub_0000000140B3AC60());
        void* (*pfnAlloc)(AllocatorRaw_1412F3300*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
        void* pWhere = pfnAlloc(pAllocator, sizeof(Impl_1412F3300), 16);
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        ::new (pWhere) Impl_1412F3300(t);
    }
    ~Payload_1412F3300()
    {
        ITarget_1412F3300* pTarget = (*reinterpret_cast<const unsigned char*>(&nValue) & 1) ? reinterpret_cast<ITarget_1412F3300*>(nValue & ~1ull) : reinterpret_cast<ITarget_1412F3300*>(this);
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
void sub_00000001412F1B00(Owner_1412F3300* pOwner, const String_1400357E0* pName, Map_1412F3300* pSettings, const Payload_1412F3300& tDone);   // 0x00000001412F1B00
struct Owner_1412F3300
{
    char a000[0x338];
    String_1400357E0 tName;                 // 0x330
    Map_1412F3300 tSettings;                        // 0x358

    void Apply(const String_1400357E0* pName, Map_1412F3300* pMap, const Payload_1412F3300& tDone) { sub_00000001412F1B00(this, pName, pMap, tDone); }
};
struct Handler_1412F3300
{
    Owner_1412F3300* pOwner;                        // 0x00

    void operator()(const int* pStatus, const Message_141382E90& tMessage);
};

// 0x00000001412F3300
void Handler_1412F3300::operator()(const int* pStatus, const Message_141382E90& tMessage)
{
    if (pStatus[0] != 0 || pStatus[1] != 0 || tMessage.tEntries.empty())
        return;
    Map_1412F3300 tSettings;
    for (const Entry_1412F3300& tEntry : tMessage.tEntries)
        tSettings[*tEntry.pName] = *tEntry.pValue;
    pOwner->tName = *tMessage.pName;
    pOwner->tSettings.Swap(tSettings);
    Owner_1412F3300* const pTheOwner = pOwner;
    Payload_1412F3300 tDone(Closure_1412F3300{pTheOwner, tMessage});
    sub_00000001412F1B00(pTheOwner, tMessage.pName, &pOwner->tSettings, tDone);
}
