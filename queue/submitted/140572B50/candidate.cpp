// iblis: std:c++17
#include <intrin.h>

template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

class RefCount_0000000140847080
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
            for (int nOnce = 1; nOnce; --nOnce) {}
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct SharedPtr_140572B50
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    SharedPtr_140572B50(const SharedPtr_140572B50& tOther, int)   // locks: empty when it has expired
    {
            VanishingLoop(1);
        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedPtr_140572B50(const SharedPtr_140572B50&);
    ~SharedPtr_140572B50()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && pCount->DecUse() == 0)
        {
            pCount->Destroy();
            if (pCount->DecWeak() == 0)
                pCount->DeleteThis();
        }
    }
};

struct Owner_140572B50;
void sub_000000014054D280(Owner_140572B50* pOwner, SharedPtr_140572B50 tValue, void* pContext, Par_E<int> nIndex, unsigned short nFlags);   // 0x000000014054D280
// iblis: differs the argument is passed as a small class

struct Owner_140572B50
{
    char pad00[0x10];
    void* pContext;                         // 0x10

    void Add(SharedPtr_140572B50 tValue, SharedPtr_140572B50 tUnused);
};

// Passes on a locked copy of tValue (empty when it has expired) when it holds an object.
// 0x0000000140572B50
void Owner_140572B50::Add(SharedPtr_140572B50 tValue, SharedPtr_140572B50 tUnused)
{
    if (tValue.pObject)
    {
        // nullptr: the callee never reads it, and what the original passes is not known.
        sub_000000014054D280(nullptr, SharedPtr_140572B50(tValue, 0), this->pContext, -1, 0);
    }
}
