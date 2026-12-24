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
struct StringView_140488DA0;
String_1400357E0* sub_0000000140488DA0(String_1400357E0* pString, const StringView_140488DA0* pSource);   // 0x0000000140488DA0
// iblis: differs this unit's own view of the types; same registers and sizes

// A string with a longer buffer of its own.
struct Text_140BAAE00
{
    long long aData[0x58 / 8];             // 0x00

    Text_140BAAE00(const Text_140BAAE00& tOther) { sub_0000000140488DA0((String_1400357E0*)this, (const StringView_140488DA0*)&tOther); }
};

class Value_140BAAE00 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140BA6C20

    bool b40;                               // 0x40
    long long n48;                          // 0x48
    int n50;                                // 0x50
    Text_140BAAE00 tText;                   // 0x58
    unsigned short nB0;                     // 0xB0
    bool bB2;                               // 0xB2
    int nB4;                                // 0xB4
    int nB8;                                // 0xB8
    int nBC;                                // 0xBC

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BAAE00
{
    Value_140BAAE00* p;
};

extern const char g_00000001416A0578[];   // 0x00000001416A0578

class RefCount_140BAAE00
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
struct Owner_140BAAE00
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BAAE00* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BAAE00(Value_140BAAE00* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0578; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BAAE00
{
    Value_140BAAE00* pObject;               // 0x00
    RefCount_140BAAE00* pRefCount;          // 0x08

    explicit Pointer_140BAAE00(Value_140BAAE00* p) : pObject(p), pRefCount((RefCount_140BAAE00*)new Owner_140BAAE00(p)) {}
    ~Pointer_140BAAE00()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BAAE00& t)
    {
        Value_140BAAE00* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BAAE00* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BAAE00* p) { Pointer_140BAAE00(p).Swap(*this); }
};

struct Loader_140BAAE00
{
    void* p00;                              // 0x00
    Pointer_140BAAE00 tValue;               // 0x08

    bool sub_0000000140BAAE00(const Base_140486450& tNode);
};

// 0x0000000140BAAE00
bool Loader_140BAAE00::sub_0000000140BAAE00(const Base_140486450& tNode)
{
    if (tNode.nType != 11)
        return false;
    Fresh_140BAAE00 tFresh;
    tFresh.p = new Value_140BAAE00(static_cast<const Value_140BAAE00&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
