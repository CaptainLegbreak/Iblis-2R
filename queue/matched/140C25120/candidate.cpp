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
struct View_1404D54C0;
String_140035890* sub_00000001404D54C0(String_140035890* pString, const View_1404D54C0* pView);   // 0x00000001404D54C0

// A string with a longer buffer of its own.
struct Text_140C25120
{
    long long aData[0x58 / 8];              // 0x00

    Text_140C25120(const Text_140C25120& tOther) { sub_00000001404D54C0((String_140035890*)this, (const View_1404D54C0*)&tOther); }
};

class Value_140C25120 : public Base_1404D2B50
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x00000001404CDAA0

    long long n40;                          // 0x40
    int n48;                                // 0x48
    Text_140C25120 tText;                   // 0x50
    unsigned short nA8;                     // 0xA8
    bool bAA;                               // 0xAA
    int nAC;                                // 0xAC
    int nB0;                                // 0xB0
    int nB4;                                // 0xB4
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};
// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140C25120
{
    Value_140C25120* p;
};

extern const char g_000000014178D6B0[];   // 0x000000014178D6B0

class RefCount_140C25120
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0xf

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
struct Owner_140C25120
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0xf
    Value_140C25120* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140C25120(Value_140C25120* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_000000014178D6B0; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140C25120
{
    Value_140C25120* pObject;               // 0x00
    RefCount_140C25120* pRefCount;          // 0x08

    explicit Pointer_140C25120(Value_140C25120* p) : pObject(p), pRefCount((RefCount_140C25120*)new Owner_140C25120(p)) {}
    ~Pointer_140C25120()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140C25120& t)
    {
        Value_140C25120* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140C25120* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140C25120* p) { Pointer_140C25120(p).Swap(*this); }
};

struct Loader_140C25120
{
    void* p00;                              // 0x00
    Pointer_140C25120 tValue;               // 0x08

    bool sub_0000000140C25120(const Base_1404D2B50& tNode);
};

// 0x0000000140C25120
bool Loader_140C25120::sub_0000000140C25120(const Base_1404D2B50& tNode)
{
    if (tNode.nType != 0xf)
        return false;
    Fresh_140C25120 tFresh;
    tFresh.p = new Value_140C25120(static_cast<const Value_140C25120&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
