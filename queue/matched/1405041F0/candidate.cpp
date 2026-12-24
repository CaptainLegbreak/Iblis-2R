// iblis: std:c++17
#include <intrin.h>

template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
// non-original, no code: a loop that vanishes; it only settles which registers the compiler hands out.
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    long DecUse() { long n = _InterlockedExchangeAdd(&nUses, -1); return n - 1; }
    long DecWeak() { long n = _InterlockedExchangeAdd(&nWeaks, -1); return n - 1; }
    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            // non-original, no code: an empty loop, settles the registers of the count
            for (int nOnce = 1; nOnce; --nOnce) {}
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct SharedPtr_1405041F0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    SharedPtr_1405041F0(const SharedPtr_1405041F0& tOther, int)   // locks: empty when it has expired
    {
            VanishingLoop(1);
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedPtr_1405041F0(const SharedPtr_1405041F0&);
    ~SharedPtr_1405041F0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && pCount->DecUse() == 0)
        {
            pCount->Destroy();
            if (pCount->DecWeak() == 0)
                pCount->DeleteThis();
        }
    }
};

struct Owner_1405041F0;
void sub_00000001404DE9D0(Owner_1405041F0* pOwner, SharedPtr_1405041F0 tValue, void* pContext, Par_E<int> nIndex, unsigned short nFlags);   // 0x00000001404DE9D0
// iblis: differs the argument is passed as a small class

struct Owner_1405041F0
{
    char pad00[0x10];
    void* pContext;                         // 0x10

    void Add(SharedPtr_1405041F0 tValue, SharedPtr_1405041F0 tUnused);
};

// Passes on a locked copy of tValue (empty when it has expired) when it holds an object.
// 0x00000001405041F0
void Owner_1405041F0::Add(SharedPtr_1405041F0 tValue, SharedPtr_1405041F0 tUnused)
{
    if (tValue.pObject)
    {
        // nullptr: the callee never reads it, and what the original passes is not known.
        sub_00000001404DE9D0(nullptr, SharedPtr_1405041F0(tValue, 0), this->pContext, -1, 0);
    }
}
