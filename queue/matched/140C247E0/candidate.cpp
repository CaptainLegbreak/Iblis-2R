// Copies a described value of the right type into a counted pointer; its limit starts at the largest value. Returns
// whether the type fitted.
#include "D2R/Allocator.h"

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// A described value: what it is, its limit, and in the class derived from it the default value itself.
class Base_1404D2B50
{
public:
    Base_1404D2B50(const Base_1404D2B50& tOther);   // 0x00000001404D2B50
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014008B4D0

    int nType;                              // 0x08
    long long nLimit;                       // 0x10
    char unk18[0x40 - 0x18];
};

class Value_140C247E0 : public Base_1404D2B50
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014008B540

    long long nValue;                       // 0x40

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140C247E0
{
    Value_140C247E0* p;
};

extern const char g_000000014178D6D0[];   // 0x000000014178D6D0

class RefCount_140C247E0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

// The count of an object made by new.
struct Owner_140C247E0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140C247E0* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140C247E0(Value_140C247E0* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_000000014178D6D0; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140C247E0
{
    Value_140C247E0* pObject;               // 0x00
    RefCount_140C247E0* pRefCount;          // 0x08

    explicit Pointer_140C247E0(Value_140C247E0* p) : pObject(p), pRefCount((RefCount_140C247E0*)new Owner_140C247E0(p)) {}
    ~Pointer_140C247E0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140C247E0& t)
    {
        Value_140C247E0* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140C247E0* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140C247E0* p) { Pointer_140C247E0(p).Swap(*this); }
};

struct Loader_140C247E0
{
    void* p00;                              // 0x00
    Pointer_140C247E0 tValue;               // 0x08

    bool sub_0000000140C247E0(const Base_1404D2B50& tNode);
};

// 0x0000000140C247E0
bool Loader_140C247E0::sub_0000000140C247E0(const Base_1404D2B50& tNode)
{
    if (tNode.nType != 0x16)
        return false;
    Fresh_140C247E0 tFresh;
    tFresh.p = new Value_140C247E0(static_cast<const Value_140C247E0&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
