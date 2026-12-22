// iblis: std:c++17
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

struct String_140035890;
struct StringView_1404D54C0;
String_140035890* sub_00000001404D54C0(String_140035890* pString, const StringView_1404D54C0* pSource);   // 0x00000001404D54C0
// iblis: differs this unit's own view of the types; same registers and sizes

// A string with a longer buffer of its own.
struct Text_140C259B0
{
    long long aData[0x58 / 8];             // 0x00

    Text_140C259B0(const Text_140C259B0& tOther) { sub_00000001404D54C0((String_140035890*)this, (const StringView_1404D54C0*)&tOther); }
};

class Value_140C259B0 : public Base_1404D2B50
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140C218F0

    bool b40;                               // 0x40
    long long n48;                          // 0x48
    int n50;                                // 0x50
    Text_140C259B0 tText;                   // 0x58
    unsigned short nB0;                     // 0xB0
    bool bB2;                               // 0xB2
    int nB4;                                // 0xB4
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140C259B0
{
    Value_140C259B0* p;
};

extern const char g_000000014178DAB8[];   // 0x000000014178DAB8

class RefCount_140C259B0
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
struct Owner_140C259B0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140C259B0* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140C259B0(Value_140C259B0* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_000000014178DAB8; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140C259B0
{
    Value_140C259B0* pObject;               // 0x00
    RefCount_140C259B0* pRefCount;          // 0x08

    explicit Pointer_140C259B0(Value_140C259B0* p) : pObject(p), pRefCount((RefCount_140C259B0*)new Owner_140C259B0(p)) {}
    ~Pointer_140C259B0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140C259B0& t)
    {
        Value_140C259B0* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140C259B0* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140C259B0* p) { Pointer_140C259B0(p).Swap(*this); }
};

struct Loader_140C259B0
{
    void* p00;                              // 0x00
    Pointer_140C259B0 tValue;               // 0x08

    bool sub_0000000140C259B0(const Base_1404D2B50& tNode);
};

// 0x0000000140C259B0
bool Loader_140C259B0::sub_0000000140C259B0(const Base_1404D2B50& tNode)
{
    if (tNode.nType != 11)
        return false;
    Fresh_140C259B0 tFresh;
    tFresh.p = new Value_140C259B0(static_cast<const Value_140C259B0&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
