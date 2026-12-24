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
struct StringView_14007E3B0;
String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const StringView_14007E3B0* pSource);   // 0x000000014007E3B0

// A string with room for 255 characters in itself.
struct Text_140BAB3E0
{
    long long aData[0x118 / 8];             // 0x00

    Text_140BAB3E0(const Text_140BAB3E0& tOther) { sub_000000014007E3B0((String_1400357E0*)this, (const StringView_14007E3B0*)&tOther); }
};

class Middle_140BAB3E0 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140498DA0

    long long n40;                          // 0x40
    Text_140BAB3E0 tText;                   // 0x48
};

class Value_140BAB3E0 : public Middle_140BAB3E0
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140498DA0

    bool b160;                              // 0x160
    int n164;                               // 0x164
    short n168;                             // 0x168

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BAB3E0
{
    Value_140BAB3E0* p;
};

extern const char g_00000001416A0318[];   // 0x00000001416A0318

class RefCount_140BAB3E0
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
struct Owner_140BAB3E0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BAB3E0* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BAB3E0(Value_140BAB3E0* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0318; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BAB3E0
{
    Value_140BAB3E0* pObject;               // 0x00
    RefCount_140BAB3E0* pRefCount;          // 0x08

    explicit Pointer_140BAB3E0(Value_140BAB3E0* p) : pObject(p), pRefCount((RefCount_140BAB3E0*)new Owner_140BAB3E0(p)) {}
    ~Pointer_140BAB3E0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BAB3E0& t)
    {
        Value_140BAB3E0* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BAB3E0* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BAB3E0* p) { Pointer_140BAB3E0(p).Swap(*this); }
};

struct Loader_140BAB3E0
{
    void* p00;                              // 0x00
    Pointer_140BAB3E0 tValue;               // 0x08

    bool sub_0000000140BAB3E0(const Base_140486450& tNode);
};

// 0x0000000140BAB3E0
bool Loader_140BAB3E0::sub_0000000140BAB3E0(const Base_140486450& tNode)
{
    if (tNode.nType != 6)
        return false;
    Fresh_140BAB3E0 tFresh;
    tFresh.p = new Value_140BAB3E0(static_cast<const Value_140BAB3E0&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
