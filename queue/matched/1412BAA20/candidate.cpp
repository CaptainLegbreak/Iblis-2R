// make_shared for an object built from a weak reference: one 0xF0 block from the default allocator holds the
// reference counts and the object; the object keeps the weak reference, builds its member at 0x30 and asks
// 0x1407AC550 for a handle through its second base. The weak reference passed by value is released at the end.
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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern const char g_000000014162C020[];   // 0x000000014162C020
extern const char g_000000014170C118[];   // 0x000000014170C118
extern const char g_000000014170C128[];   // 0x000000014170C128
extern const char g_000000014170C0E0[];   // 0x000000014170C0E0

#include <new>
struct Shared_1412B9930;
struct InPlace_1412BAA20 {};

struct RefCount_1412BAA20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct WeakRef_1412BAA20
{
    void* pObject;                          // 0x00
    RefCount_1412BAA20* pRep;               // 0x08

    WeakRef_1412BAA20(const WeakRef_1412BAA20& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
    ~WeakRef_1412BAA20()
    {
        RefCount_1412BAA20* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Base_1412BAA20
{
    const void* pVtbl;                      // 0x00
    Base_1412BAA20() { pVtbl = g_000000014170C118; }
};
struct SecondBase_1412BAA20
{
    const void* pVtbl;                      // 0x00
};
struct Object_1407AC550;
Object_1407AC550* sub_00000001407AC550(void* pArg0, void* pArg1);   // 0x00000001407AC550
class Owner_1412B9930
{
public:
    Owner_1412B9930();   // 0x00000001412B9930

    char aUnknown00[0xA0];
    Shared_1412B9930* pShared;          // 0xA0
};

struct Object_1412BAA20 : Base_1412BAA20, SecondBase_1412BAA20
{
    void* pHandle;                          // 0x10
    WeakRef_1412BAA20 tSource;              // 0x18
    char aUnk28[0x08];
    union Member
    {
        Member() {}
        ~Member() {}
        Owner_1412B9930 tOwner;
    } uMember;                              // 0x30
    char aUnkD8[0x08];

    Object_1412BAA20(const WeakRef_1412BAA20& tFrom) : tSource(tFrom)
    {
        Base_1412BAA20::pVtbl = g_000000014170C128;
        SecondBase_1412BAA20::pVtbl = g_000000014170C0E0;
        new (&uMember.tOwner) Owner_1412B9930();
        pHandle = ((void*)sub_00000001407AC550((void*)(static_cast<SecondBase_1412BAA20*>(this)), (void*)uMember.tOwner.pShared));
    }
};

struct SharedBlock_1412BAA20
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    union Storage
    {
        Storage() {}
        ~Storage() {}
        Object_1412BAA20 tObject;
    } uStorage;                             // 0x10

    static void* operator new(unsigned long long nSize) noexcept;
    SharedBlock_1412BAA20(const WeakRef_1412BAA20& tFrom) : nUses(1), nWeaks(1)
    {
        pVtbl = g_000000014162C020;
        new (&uStorage.tObject) Object_1412BAA20(tFrom);
    }
};

inline IAllocator* GetAllocator_1412BAA20()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}
inline void* SharedBlock_1412BAA20::operator new(unsigned long long nSize) noexcept
{
    return GetAllocator_1412BAA20()->Alloc(nSize, 0x10);
}

struct Shared_1412BAA20
{
    Object_1412BAA20* pObject;              // 0x00
    SharedBlock_1412BAA20* pBlock;          // 0x08
};


struct Factory_1412BAA20
{
    Shared_1412BAA20 Make(WeakRef_1412BAA20 tFrom);   // 0x00000001412BAA20
};

// 0x00000001412BAA20
Shared_1412BAA20 Factory_1412BAA20::Make(WeakRef_1412BAA20 tFrom)
{
    SharedBlock_1412BAA20* pBlock = new SharedBlock_1412BAA20(tFrom);
    Shared_1412BAA20 tResult;
    tResult.pObject = &pBlock->uStorage.tObject;
    tResult.pBlock = pBlock;
    return tResult;
}
