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
struct Text_140BAA9D0
{
    long long aData[0x58 / 8];             // 0x00

    Text_140BAA9D0(const Text_140BAA9D0& tOther) { sub_0000000140488DA0((String_1400357E0*)this, (const StringView_140488DA0*)&tOther); }
};

struct View_14007E1A0;
String_1400357E0* sub_000000014007E1A0(String_1400357E0* pString, const View_14007E1A0* pSource);   // 0x000000014007E1A0

// A string with a shorter buffer of its own.
struct Name_140BAA9D0
{
    long long aData[0x30 / 8];              // 0x00

    Name_140BAA9D0(const Name_140BAA9D0& tOther) { sub_000000014007E1A0((String_1400357E0*)this, (const View_14007E1A0*)&tOther); }
};
class Value_140BAA9D0 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x0000000140481690

    bool b40;                               // 0x40
    long long n48;                          // 0x48
    Text_140BAA9D0 tFirst;                  // 0x50
    Text_140BAA9D0 tSecond;                 // 0xA8
    bool b100;                              // 0x100
    bool b101;                              // 0x101
    bool b102;                              // 0x102
    bool b103;                              // 0x103
    Name_140BAA9D0 tName;                   // 0x108
    int n138;                               // 0x138
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BAA9D0
{
    Value_140BAA9D0* p;
};

extern const char g_00000001416A05B8[];   // 0x00000001416A05B8

class RefCount_140BAA9D0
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
struct Owner_140BAA9D0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BAA9D0* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BAA9D0(Value_140BAA9D0* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A05B8; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BAA9D0
{
    Value_140BAA9D0* pObject;               // 0x00
    RefCount_140BAA9D0* pRefCount;          // 0x08

    explicit Pointer_140BAA9D0(Value_140BAA9D0* p) : pObject(p), pRefCount((RefCount_140BAA9D0*)new Owner_140BAA9D0(p)) {}
    ~Pointer_140BAA9D0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BAA9D0& t)
    {
        Value_140BAA9D0* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BAA9D0* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BAA9D0* p) { Pointer_140BAA9D0(p).Swap(*this); }
};

struct Loader_140BAA9D0
{
    void* p00;                              // 0x00
    Pointer_140BAA9D0 tValue;               // 0x08

    bool sub_0000000140BAA9D0(const Base_140486450& tNode);
};

// 0x0000000140BAA9D0
bool Loader_140BAA9D0::sub_0000000140BAA9D0(const Base_140486450& tNode)
{
    if (tNode.nType != 10)
        return false;
    Fresh_140BAA9D0 tFresh;
    tFresh.p = new Value_140BAA9D0(static_cast<const Value_140BAA9D0&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
