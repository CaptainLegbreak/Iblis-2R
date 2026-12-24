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
struct View_140488DA0;
String_1400357E0* sub_0000000140488DA0(String_1400357E0* pString, const View_140488DA0* pView);   // 0x0000000140488DA0

// A string with a longer buffer of its own.
struct Text_140BAA570
{
    long long aData[0x58 / 8];              // 0x00

    Text_140BAA570(const Text_140BAA570& tOther) { sub_0000000140488DA0((String_1400357E0*)this, (const View_140488DA0*)&tOther); }
};

class Value_140BAA570 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x00000001404816F0

    long long n40;                          // 0x40
    int n48;                                // 0x48
    Text_140BAA570 tText;                   // 0x50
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
struct Fresh_140BAA570
{
    Value_140BAA570* p;
};

extern const char g_00000001416A0250[];   // 0x00000001416A0250

class RefCount_140BAA570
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
struct Owner_140BAA570
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0xf
    Value_140BAA570* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BAA570(Value_140BAA570* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0250; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BAA570
{
    Value_140BAA570* pObject;               // 0x00
    RefCount_140BAA570* pRefCount;          // 0x08

    explicit Pointer_140BAA570(Value_140BAA570* p) : pObject(p), pRefCount((RefCount_140BAA570*)new Owner_140BAA570(p)) {}
    ~Pointer_140BAA570()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BAA570& t)
    {
        Value_140BAA570* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BAA570* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BAA570* p) { Pointer_140BAA570(p).Swap(*this); }
};

struct Loader_140BAA570
{
    void* p00;                              // 0x00
    Pointer_140BAA570 tValue;               // 0x08

    bool sub_0000000140BAA570(const Base_140486450& tNode);
};

// 0x0000000140BAA570
bool Loader_140BAA570::sub_0000000140BAA570(const Base_140486450& tNode)
{
    if (tNode.nType != 0xf)
        return false;
    Fresh_140BAA570 tFresh;
    tFresh.p = new Value_140BAA570(static_cast<const Value_140BAA570&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
