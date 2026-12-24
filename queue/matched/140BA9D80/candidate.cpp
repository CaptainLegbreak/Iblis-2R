// Copies a described value of the right type into a counted pointer; its limit starts at the largest value. Returns
// whether the type fitted.
#include "D2R/Allocator.h"

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// A described value: what it is, its limit, and in the class derived from it the default value itself.
class Base_140486450
{
public:
    Base_140486450(const Base_140486450& tOther);   // 0x0000000140486450
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014007C3A0

    int nType;                              // 0x08
    long long nLimit;                       // 0x10
    char unk18[0x40 - 0x18];
};

// An optional int.
struct Optional_140BA9D80
{
    int nValue;                             // 0x00
    bool bEngaged;                          // 0x04

    Optional_140BA9D80(const Optional_140BA9D80& tOther) : bEngaged(tOther.bEngaged)
    {
        if (bEngaged)
            nValue = tOther.nValue;
    }
};

class Value_140BA9D80 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140BA6D20

    long long n40;                          // 0x40
    long long n48;                          // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    Optional_140BA9D80 tOptional;           // 0x54

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BA9D80
{
    Value_140BA9D80* p;
};

extern const char g_00000001416A02B0[];   // 0x00000001416A02B0

class RefCount_140BA9D80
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
struct Owner_140BA9D80
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BA9D80* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BA9D80(Value_140BA9D80* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A02B0; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BA9D80
{
    Value_140BA9D80* pObject;               // 0x00
    RefCount_140BA9D80* pRefCount;          // 0x08

    explicit Pointer_140BA9D80(Value_140BA9D80* p) : pObject(p), pRefCount((RefCount_140BA9D80*)new Owner_140BA9D80(p)) {}
    ~Pointer_140BA9D80()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BA9D80& t)
    {
        Value_140BA9D80* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BA9D80* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BA9D80* p) { Pointer_140BA9D80(p).Swap(*this); }
};

struct Loader_140BA9D80
{
    void* p00;                              // 0x00
    Pointer_140BA9D80 tValue;               // 0x08

    bool sub_0000000140BA9D80(const Base_140486450& tNode);
};

// 0x0000000140BA9D80
bool Loader_140BA9D80::sub_0000000140BA9D80(const Base_140486450& tNode)
{
    if (tNode.nType != 0x14)
        return false;
    Fresh_140BA9D80 tFresh;
    tFresh.p = new Value_140BA9D80(static_cast<const Value_140BA9D80&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
