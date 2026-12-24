#include <algorithm>
#include <initializer_list>
#include <intrin.h>

struct SparseSet_1404F9E80
{
    char unk0x00[0x20];
    unsigned int* pPackedBegin;     // 0x20
    unsigned int* pPackedEnd;       // 0x28
    unsigned long long size() const { return pPackedEnd - pPackedBegin; }
};
struct Pool_1404DA110 : SparseSet_1404F9E80 {};
struct Pool_140526160 : SparseSet_1404F9E80 {};
struct Registry_1404DA110
{
    Pool_1404DA110& Assure(); // 0x00000001404DA110
};
struct Registry_140526160
{
    Pool_140526160& Assure(); // 0x0000000140526160
};

struct RefCount_1404F9E80
{
    void* pVtable;
    long nUses;                     // 0x08
    long nWeaks;

    bool IncrefNz()
    {
        volatile long& nVolatileUses = reinterpret_cast<volatile long&>(nUses);
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nVolatileUses));
        while (nCount != 0) {
            const long nOld = _InterlockedCompareExchange(&nVolatileUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
struct Weak_1404F9E80 { void* pObject; RefCount_1404F9E80* pRefCount; };
struct Strong_1404F9E80
{
    void* pObject;
    RefCount_1404F9E80* pRefCount;
    explicit Strong_1404F9E80(const Weak_1404F9E80& tWeak) : pObject(tWeak.pObject), pRefCount(tWeak.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct View_1404F9E80
{
    Pool_140526160* pSecond;        // 0x00
    Pool_1404DA110* pFirst;         // 0x08
    char tFilter;                   // 0x10
    const SparseSet_1404F9E80* pLeading;   // 0x18
};
struct Visitor_1404F9E80
{
    void* pRegistry;
    void* pOwner;
    Strong_1404F9E80 tTarget;
};
void sub_0000000140525E90(View_1404F9E80* pView, Visitor_1404F9E80* pVisitor); // 0x140525E90

// 0x1404F9E80
void sub_00000001404F9E80(void* pOwner, void* pRegistry, Weak_1404F9E80* pTarget)
{
    Pool_1404DA110& tFirst = static_cast<Registry_1404DA110*>(pRegistry)->Assure();
    Pool_140526160& tSecond = static_cast<Registry_140526160*>(pRegistry)->Assure();
    View_1404F9E80 tView;
    tView.pSecond = &tSecond;
    tView.pFirst = &tFirst;
    tView.pLeading = (std::max)({ static_cast<const SparseSet_1404F9E80*>(&tFirst), static_cast<const SparseSet_1404F9E80*>(&tSecond) },
                                [](const SparseSet_1404F9E80* pLhs, const SparseSet_1404F9E80* pRhs) { const unsigned long long nLhs = pLhs->size(); return pRhs->size() < nLhs; });
    Visitor_1404F9E80 tVisitor = { pRegistry, pOwner, Strong_1404F9E80(*pTarget) };
    sub_0000000140525E90(&tView, &tVisitor);
}
