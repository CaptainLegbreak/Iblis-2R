// iblis: std:c++17
#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Held_141313C50
{
    virtual void Destroy(unsigned int nFlags);
};

// A callable kept in a tagged slot: in place (32 bytes) or on the heap; the value 1 alone means empty.
struct Callback_141311F30
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    Held_141313C50* Get()
    {
        return tTagged.bHeap ? (Held_141313C50*)(tTagged.nValue & ~1ull) : (Held_141313C50*)&tTagged;
    }
    Callback_141311F30() : aInline()
    {
        tTagged.nValue = 1;
    }
    Callback_141311F30(Callback_141311F30&& tOther) : aInline()
    {
        tTagged.nValue = 1;
        sub_000000014008F8C0(&tTagged.nValue, &tOther.tTagged.nValue);
    }
    ~Callback_141311F30()
    {
        if (Held_141313C50* pHeld = Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

inline Callback_141311F30 Wrap_141311F30(Callback_141311F30 tCallback)
{
    return Callback_141311F30(static_cast<Callback_141311F30&&>(tCallback));
}

extern const char g_00000001417F6E20[];   // 0x00000001417F6E20

// The slot the entry keeps: an empty callback is replaced by a do-nothing one held in place.
struct Handler_141311F30
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aInline[0x20];        // 0x08

    Handler_141311F30(Callback_141311F30 tCallback)
    {
        if (!tCallback.Get())
            *reinterpret_cast<const void**>(this) = g_00000001417F6E20;
        else
        {
            tTagged.nValue = 1;
            sub_000000014008F8C0(&tTagged.nValue, &tCallback.tTagged.nValue);
        }
    }
};

class RefCount_141313C50
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

extern const char g_00000001417320F0[];   // 0x00000001417320F0
extern const char g_00000001417F6E50[];   // 0x00000001417F6E50
extern const char g_00000001417F71B8[];   // 0x00000001417F71B8

struct Inner_141311F30
{
    const void* pVtbl;              // 0x00
};

struct Thing_141311F30
{
    const void* pVtbl;              // 0x00
    Inner_141311F30* pInner;        // 0x08
    RefCount_141313C50* pInnerRep;  // 0x10
};

struct InnerRep_141311F30
{
    const void* pVtbl;              // 0x00
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
    Inner_141311F30 tObject;        // 0x10
    InnerRep_141311F30()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.pVtbl = g_00000001417F71B8;
    }
};

struct ThingRep_141311F30
{
    const void* pVtbl;              // 0x00
    volatile long nUses;            // 0x08
    volatile long nWeaks;           // 0x0C
    Thing_141311F30 tObject;        // 0x10
    ThingRep_141311F30()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_00000001417320F0;
        tObject.pVtbl = g_00000001417F6E50;
        tObject.pInner = nullptr;
        tObject.pInnerRep = nullptr;
    }
};

struct Text_141313CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18
    ~Text_141313CF0()
    {
        if ((nCapacity & 0x8000000000000000ull) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
Text_141313CF0 sub_0000000141313CF0();   // 0x0000000141313CF0

struct SharedRef_141311F30
{
    Thing_141311F30* pObject;           // 0x00
    RefCount_141313C50* pRefCount;      // 0x08

    SharedRef_141311F30(Thing_141311F30* pThing, RefCount_141313C50* pCount) : pObject(pThing), pRefCount(pCount) {}
    SharedRef_141311F30(const SharedRef_141311F30& tOther)
    {
        pObject = tOther.pObject;
        RefCount_141313C50* pCount = tOther.pRefCount;
        pRefCount = pCount;
        if (pCount)
        {
            for (long n = pCount->nUses; ; )
            {
                if (!n)
                {
                    pObject = nullptr;
                    break;
                }
                long nSeen = _InterlockedCompareExchange(&pCount->nUses, n + 1, n);
                if (nSeen == n)
                    break;
                n = nSeen;
            }
        }
    }
    ~SharedRef_141311F30()
    {
        RefCount_141313C50* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Entry_141313EB0
{
    Text_141313CF0 tText;                   // 0x00
    Handler_141311F30 tHandler;             // 0x28
    SharedRef_141311F30 tRef;               // 0x50
    int nState;                             // 0x60

    ~Entry_141313EB0();   // 0x0000000141313C50
};

struct Vector_141313EB0
{
    Entry_141313EB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Entry_141313EB0& EmplaceBack(const Entry_141313EB0& tValue);   // 0x0000000141313EB0
};

struct Owner_141311F30
{
    char ab00[0x48];
    Vector_141313EB0 tEntries;              // 0x48

    Inner_141311F30* Add();
};

// Makes a shared object holding a fresh shared inner object, adds an entry for it (default text, an empty callback,
// a reference to the object, state 0) and returns the inner object.
// 0x0000000141311F30
Inner_141311F30* Owner_141311F30::Add()
{
    ThingRep_141311F30* pThingRep = new (GetAllocator()->Allocate(0x28, 0x10)) ThingRep_141311F30;
    Thing_141311F30* pThing = &pThingRep->tObject;
    InnerRep_141311F30* pInnerRep = new (GetAllocator()->Allocate(0x18, 0x10)) InnerRep_141311F30;
    RefCount_141313C50* pOld = pThing->pInnerRep;
    pThing->pInner = &pInnerRep->tObject;
    pThing->pInnerRep = reinterpret_cast<RefCount_141313C50*>(pInnerRep);
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
    }
    SharedRef_141311F30 tThing(pThing, reinterpret_cast<RefCount_141313C50*>(pThingRep));
    Vector_141313EB0* pEntries = &tEntries;
    pEntries->EmplaceBack(Entry_141313EB0{ sub_0000000141313CF0(), Handler_141311F30(Wrap_141311F30(Callback_141311F30())), tThing, 0 });
    return tThing.pObject->pInner;
}
