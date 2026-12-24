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
struct Optional_140BAA080
{
    int nValue;                             // 0x00
    bool bEngaged;                          // 0x04

    Optional_140BAA080(const Optional_140BAA080& tOther) : bEngaged(tOther.bEngaged)
    {
        if (bEngaged)
            nValue = tOther.nValue;
    }
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string with room for 15 characters in itself.
struct Text_140BAA080
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_140BAA080(const Text_140BAA080& tOther) { sub_000000014005CDB0((String_1400357E0*)this, tOther.pData, tOther.nSize); }
};

class Value_140BAA080 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140BA6CB0

    long long n40;                          // 0x40
    bool b48;                               // 0x48
    bool b49;                               // 0x49
    Optional_140BAA080 tOptional;           // 0x4C
    alignas(8) int n58;                                // 0x58
    long long n60;                          // 0x60
    long long n68;                          // 0x68

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BAA080
{
    Value_140BAA080* p;
};

extern const char g_00000001416A0620[];   // 0x00000001416A0620

class RefCount_140BAA080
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
struct Owner_140BAA080
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BAA080* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BAA080(Value_140BAA080* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0620; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BAA080
{
    Value_140BAA080* pObject;               // 0x00
    RefCount_140BAA080* pRefCount;          // 0x08

    explicit Pointer_140BAA080(Value_140BAA080* p) : pObject(p), pRefCount((RefCount_140BAA080*)new Owner_140BAA080(p)) {}
    ~Pointer_140BAA080()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BAA080& t)
    {
        Value_140BAA080* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BAA080* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BAA080* p) { Pointer_140BAA080(p).Swap(*this); }
};

struct Loader_140BAA080
{
    void* p00;                              // 0x00
    Pointer_140BAA080 tValue;               // 0x08

    bool sub_0000000140BAA080(const Base_140486450& tNode);
};

// 0x0000000140BAA080
bool Loader_140BAA080::sub_0000000140BAA080(const Base_140486450& tNode)
{
    if (tNode.nType != 0x12)
        return false;
    Fresh_140BAA080 tFresh;
    tFresh.p = new Value_140BAA080(static_cast<const Value_140BAA080&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
