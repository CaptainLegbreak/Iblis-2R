// iblis: std:c++17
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

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with room for 15 characters in itself.
struct Text_140BA9AC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_140BA9AC0(const Text_140BA9AC0& tOther) { sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, tOther.nSize); }
};

class Value_140BA9AC0 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140498DA0

    long long n40;                          // 0x40
    Text_140BA9AC0 tText;                   // 0x48

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BA9AC0
{
    Value_140BA9AC0* p;
};

extern const char g_00000001416A0318[];   // 0x00000001416A0318

class RefCount_140BA9AC0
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
struct Owner_140BA9AC0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BA9AC0* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BA9AC0(Value_140BA9AC0* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0318; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BA9AC0
{
    Value_140BA9AC0* pObject;               // 0x00
    RefCount_140BA9AC0* pRefCount;          // 0x08

    explicit Pointer_140BA9AC0(Value_140BA9AC0* p) : pObject(p), pRefCount((RefCount_140BA9AC0*)new Owner_140BA9AC0(p)) {}
    ~Pointer_140BA9AC0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BA9AC0& t)
    {
        Value_140BA9AC0* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BA9AC0* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BA9AC0* p) { Pointer_140BA9AC0(p).Swap(*this); }
};

struct Loader_140BA9AC0
{
    void* p00;                              // 0x00
    Pointer_140BA9AC0 tValue;               // 0x08

    bool sub_0000000140BA9AC0(const Base_140486450& tNode);
};

// 0x0000000140BA9AC0
bool Loader_140BA9AC0::sub_0000000140BA9AC0(const Base_140486450& tNode)
{
    if (tNode.nType != 0x17)
        return false;
    Fresh_140BA9AC0 tFresh;
    tFresh.p = new Value_140BA9AC0(static_cast<const Value_140BA9AC0&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
