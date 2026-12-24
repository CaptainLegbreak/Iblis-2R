// Copies a described value of the right type into a counted pointer; its limit starts at the largest value. Returns
// whether the type fitted.
#include "D2R/Allocator.h"
#include <string.h>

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

struct String_140035890
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
struct StringView_1404D54C0;
String_140035890* sub_00000001404D54C0(String_140035890* pString, const StringView_1404D54C0* pSource);   // 0x00000001404D54C0
// iblis: differs this unit's own view of the types; same registers and sizes

// A string with room for 0x2ED characters in itself.
struct LongText_140C24F10
{
    char* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    unsigned long long nCapacity;           // 0x010
    char aBuffer[0x2F0];                    // 0x018

    __forceinline LongText_140C24F10(const LongText_140C24F10& tOther) : pData(aBuffer), nSize(0), nCapacity(0x800000000000000F)
    {
        pData[0] = 0;
        const char* const pText = tOther.pData;
        const unsigned long long nLength = tOther.nSize;
        nCapacity = 0x80000000000002ED;
        ((String_140035890*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

// A string with a shorter buffer of its own.
struct Text_140C24F10
{
    long long aData[0x58 / 8];             // 0x00

    Text_140C24F10(const Text_140C24F10& tOther) { sub_00000001404D54C0((String_140035890*)this, (const StringView_1404D54C0*)&tOther); }
};

class Value_140C24F10 : public Base_1404D2B50
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x00000001406B6920

    int n40;                                // 0x40
    long long n48;                          // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    LongText_140C24F10 tLong;               // 0x58
    Text_140C24F10 tText;                   // 0x360
    long long n3B8;                         // 0x3B8
    long long n3C0;                         // 0x3C0

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140C24F10
{
    Value_140C24F10* p;
};

extern const char g_000000014178DA30[];   // 0x000000014178DA30

class RefCount_140C24F10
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
struct Owner_140C24F10
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140C24F10* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140C24F10(Value_140C24F10* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_000000014178DA30; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140C24F10
{
    Value_140C24F10* pObject;               // 0x00
    RefCount_140C24F10* pRefCount;          // 0x08

    explicit Pointer_140C24F10(Value_140C24F10* p) : pObject(p), pRefCount((RefCount_140C24F10*)new Owner_140C24F10(p)) {}
    ~Pointer_140C24F10()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140C24F10& t)
    {
        Value_140C24F10* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140C24F10* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140C24F10* p) { Pointer_140C24F10(p).Swap(*this); }
};

struct Loader_140C24F10
{
    void* p00;                              // 0x00
    Pointer_140C24F10 tValue;               // 0x08

    bool sub_0000000140C24F10(const Base_1404D2B50& tNode);
};

// 0x0000000140C24F10
bool Loader_140C24F10::sub_0000000140C24F10(const Base_1404D2B50& tNode)
{
    if (tNode.nType != 0x10)
        return false;
    Fresh_140C24F10 tFresh;
    tFresh.p = new Value_140C24F10(static_cast<const Value_140C24F10&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
