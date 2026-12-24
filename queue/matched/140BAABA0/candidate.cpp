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

// Strings with room for their text in place, by the size of that room.
template <int N> struct Text_140BAABA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    alignas(8) char aBuffer[N];             // 0x18

    __forceinline Text_140BAABA0(const Text_140BAABA0& tOther) { Copy(this, &tOther); }
};
struct String_1400357E0;
struct View_140488DA0;
struct View_140493180;
struct String_1404883D0;
struct StringView_1404883D0;
struct StringView_14007E3B0;
String_1400357E0* sub_0000000140488DA0(String_1400357E0* pString, const View_140488DA0* pView);   // 0x0000000140488DA0
String_1400357E0* sub_0000000140493180(String_1400357E0* pString, const View_140493180* pView);   // 0x0000000140493180
String_1404883D0* sub_00000001404883D0(String_1404883D0* pString, const StringView_1404883D0* pSource);   // 0x00000001404883D0
String_1400357E0* sub_000000014007E3B0(String_1400357E0* pString, const StringView_14007E3B0* pSource);   // 0x000000014007E3B0
__forceinline void Copy(Text_140BAABA0<0x40>* p, const Text_140BAABA0<0x40>* t) { sub_0000000140488DA0((String_1400357E0*)p, (const View_140488DA0*)t); }
__forceinline void Copy(Text_140BAABA0<0x80>* p, const Text_140BAABA0<0x80>* t) { sub_0000000140493180((String_1400357E0*)p, (const View_140493180*)t); }
__forceinline void Copy(Text_140BAABA0<0x79>* p, const Text_140BAABA0<0x79>* t) { sub_00000001404883D0((String_1404883D0*)p, (const StringView_1404883D0*)t); }
__forceinline void Copy(Text_140BAABA0<0x100>* p, const Text_140BAABA0<0x100>* t) { sub_000000014007E3B0((String_1400357E0*)p, (const StringView_14007E3B0*)t); }

class Value_140BAABA0 : public Base_140486450
{
public:
    virtual void* Destroy(unsigned int nFlags);   // 0x00000001404813A0

    Text_140BAABA0<0x40> t40;               // 0x40
    Text_140BAABA0<0x40> t98;               // 0x98
    Text_140BAABA0<0x80> tF0;               // 0xF0
    Text_140BAABA0<0x79> t188;              // 0x188
    int n220;                               // 0x220
    int n224;                               // 0x224
    int n228;                               // 0x228
    int n22C;                               // 0x22C
    bool b230;                              // 0x230
    bool b231;                              // 0x231
    bool b232;                              // 0x232
    bool b233;                              // 0x233
    bool b234;                              // 0x234
    bool b235;                              // 0x235
    bool b236;                              // 0x236
    bool b237;                              // 0x237
    Text_140BAABA0<0x100> t238;             // 0x238
    int n350;                               // 0x350
    bool b354;                              // 0x354

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// Non-original: the new object's pointer passes through a struct, which gives the constructor's temporaries the original's registers.
struct Fresh_140BAABA0
{
    Value_140BAABA0* p;
};

extern const char g_00000001416A0338[];   // 0x00000001416A0338

class RefCount_140BAABA0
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
struct Owner_140BAABA0
{
    const void* pVtbl;                      // 0x00
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    Value_140BAABA0* pObject;               // 0x10
    void* pDeleter;                         // 0x18  empty: never set

    Owner_140BAABA0(Value_140BAABA0* p) : nUses(1), nWeaks(1), pObject(p) { pVtbl = g_00000001416A0338; }

    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct Pointer_140BAABA0
{
    Value_140BAABA0* pObject;               // 0x00
    RefCount_140BAABA0* pRefCount;          // 0x08

    explicit Pointer_140BAABA0(Value_140BAABA0* p) : pObject(p), pRefCount((RefCount_140BAABA0*)new Owner_140BAABA0(p)) {}
    ~Pointer_140BAABA0()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(Pointer_140BAABA0& t)
    {
        Value_140BAABA0* p = pObject;
        pObject = t.pObject;
        t.pObject = p;
        RefCount_140BAABA0* c = pRefCount;
        pRefCount = t.pRefCount;
        t.pRefCount = c;
    }
    void Reset(Value_140BAABA0* p) { Pointer_140BAABA0(p).Swap(*this); }
};

struct Loader_140BAABA0
{
    void* p00;                              // 0x00
    Pointer_140BAABA0 tValue;               // 0x08

    bool sub_0000000140BAABA0(const Base_140486450& tNode);
};

// 0x0000000140BAABA0
bool Loader_140BAABA0::sub_0000000140BAABA0(const Base_140486450& tNode)
{
    if (tNode.nType != 9)
        return false;
    Fresh_140BAABA0 tFresh;
    tFresh.p = new Value_140BAABA0(static_cast<const Value_140BAABA0&>(tNode));
    tValue.Reset(tFresh.p);
    if (!tValue.pObject)
        return false;
    tValue.pObject->nLimit = 0x7FFFFFFFFFFFFFFF;
    return true;
}
