// Copies a described value of the right type into a counted pointer; its limit starts at the largest value. Returns
// whether the type fitted.
#include "D2R/Allocator.h"
#include <string.h>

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

struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct StringView_140488DA0;
String_1400357E0* sub_0000000140488DA0(String_1400357E0* pString, const StringView_140488DA0* pSource);   // 0x0000000140488DA0
// iblis: differs this unit's own view of the types; same registers and sizes

// A string with room for 0x2ED characters in itself.
struct LongText_140BAA360
{
    char* pData;                            // 0x000
    unsigned long long nSize;               // 0x008
    unsigned long long nCapacity;           // 0x010
    char aBuffer[0x2F0];                    // 0x018

    __forceinline LongText_140BAA360(const LongText_140BAA360& tOther) : pData(aBuffer), nSize(0), nCapacity(0x800000000000000F)
    {
        pData[0] = 0;
        const char* const pText = tOther.pData;
        const unsigned long long nLength = tOther.nSize;
        nCapacity = 0x80000000000002ED;
        ((String_1400357E0*)this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
};

// A string with a shorter buffer of its own.
struct Text_140BAA360
{
    long long aData[0x58 / 8];             // 0x00

    Text_140BAA360(const Text_140BAA360& tOther) { sub_0000000140488DA0((String_1400357E0*)this, (const StringView_140488DA0*)&tOther); }
};

class Value_140BAA360 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140647170

    int n40;                                // 0x40
    long long n48;                          // 0x48
    int n50;                                // 0x50
    int n54;                                // 0x54
    LongText_140BAA360 tLong;               // 0x58
    Text_140BAA360 tText;                   // 0x360
    long long n3B8;                         // 0x3B8
    long long n3C0;                         // 0x3C0

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BAA360
{
    Value_140BAA360* p;
};

extern const char g_00000001416A0558[];   // 0x00000001416A0558

class RefCount_140BAA360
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
struct Owner_140BAA360
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BAA360* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BAA360(Value_140BAA360* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0558; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BAA360
{
    Value_140BAA360* pObject;               // 0x00
    RefCount_140BAA360* pRefCount;          // 0x08

    explicit Pointer_140BAA360(Value_140BAA360* p) : pObject(p), pRefCount((RefCount_140BAA360*)new Owner_140BAA360(p)) {}
    ~Pointer_140BAA360()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BAA360& t)
    {
        Value_140BAA360* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BAA360* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BAA360* p) { Pointer_140BAA360(p).Swap(*this); }
};

struct Loader_140BAA360
{
    void* p00;                              // 0x00
    Pointer_140BAA360 tValue;               // 0x08

    bool sub_0000000140BAA360(const Base_140486450& tNode);
};

// 0x0000000140BAA360
bool Loader_140BAA360::sub_0000000140BAA360(const Base_140486450& tNode)
{
    if (tNode.nType != 0x10)
        return false;
    Fresh_140BAA360 tFresh;
    tFresh.p = new Value_140BAA360(static_cast<const Value_140BAA360&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
