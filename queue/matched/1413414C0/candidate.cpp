// make_shared for an object built from a weak reference: one 0xF0 block from the default allocator holds the
// reference counts and the object; the object keeps the weak reference, builds its member at 0x30 and asks
// 0x14081D670 for a handle through its second base. The weak reference passed by value is released at the end.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern const char g_00000001417187A8[];   // 0x00000001417187A8
extern const char g_00000001417F96B8[];   // 0x00000001417F96B8
extern const char g_00000001417F9630[];   // 0x00000001417F9630
extern const char g_00000001417F96C8[];   // 0x00000001417F96C8

#include <new>
struct Shared_1413403D0;
struct InPlace_1413414C0 {};

struct RefCount_1413414C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct WeakRef_1413414C0
{
    void* pObject;                          // 0x00
    RefCount_1413414C0* pRep;               // 0x08

    WeakRef_1413414C0(const WeakRef_1413414C0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    ~WeakRef_1413414C0()
    {
        RefCount_1413414C0* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Base_1413414C0
{
    const void* pVtbl;                      // 0x00
    Base_1413414C0() { pVtbl = g_00000001417F96B8; }
};
struct SecondBase_1413414C0
{
    const void* pVtbl;                      // 0x00
};
struct Object_14081D670;
Object_14081D670* sub_000000014081D670(void* pArg0, void* pArg1);   // 0x000000014081D670
class Owner_1413403D0
{
public:
    Owner_1413403D0();   // 0x00000001413403D0

    char aUnknown00[0xA0];
    Shared_1413403D0* pShared;          // 0xA0
};

struct Object_1413414C0 : Base_1413414C0, SecondBase_1413414C0
{
    void* pHandle;                          // 0x10
    WeakRef_1413414C0 tSource;              // 0x18
    char aUnk28[0x08];
    union Member
    {
        Member() {}
        ~Member() {}
        Owner_1413403D0 tOwner;
    } uMember;                              // 0x30
    char aUnkD8[0x08];

    Object_1413414C0(const WeakRef_1413414C0& tFrom) : tSource(tFrom)
    {
        Base_1413414C0::pVtbl = g_00000001417F9630;
        SecondBase_1413414C0::pVtbl = g_00000001417F96C8;
        new (&uMember.tOwner) Owner_1413403D0();
        pHandle = ((void*)sub_000000014081D670((void*)(static_cast<SecondBase_1413414C0*>(this)), (void*)uMember.tOwner.pShared));
    }
};

struct SharedBlock_1413414C0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    union Storage
    {
        Storage() {}
        ~Storage() {}
        Object_1413414C0 tObject;
    } uStorage;                             // 0x10

    static void* operator new(unsigned long long nSize) noexcept;
    SharedBlock_1413414C0(const WeakRef_1413414C0& tFrom) : nUses(1), nWeaks(1)
    {
        pVtbl = g_00000001417187A8;
        new (&uStorage.tObject) Object_1413414C0(tFrom);
    }
};

inline IAllocator* GetAllocator_1413414C0()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
inline void* SharedBlock_1413414C0::operator new(unsigned long long nSize) noexcept
{
    return GetAllocator_1413414C0()->Alloc(nSize, 0x10);
}

struct Shared_1413414C0
{
    Object_1413414C0* pObject;              // 0x00
    SharedBlock_1413414C0* pBlock;          // 0x08
};


struct Factory_1413414C0
{
    Shared_1413414C0 Make(WeakRef_1413414C0 tFrom);   // 0x00000001413414C0
};

// 0x00000001413414C0
Shared_1413414C0 Factory_1413414C0::Make(WeakRef_1413414C0 tFrom)
{
    SharedBlock_1413414C0* pBlock = new SharedBlock_1413414C0(tFrom);
    Shared_1413414C0 tResult;
    tResult.pObject = &pBlock->uStorage.tObject;
    tResult.pBlock = pBlock;
    return tResult;
}
