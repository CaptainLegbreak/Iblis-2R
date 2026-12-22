#include <algorithm>
#include <initializer_list>
#include <intrin.h>

struct SparseSet_140568890
{
    char unk0x00[0x20];
    unsigned int* pPackedBegin;     // 0x20
    unsigned int* pPackedEnd;       // 0x28
    unsigned long long size() const { return pPackedEnd - pPackedBegin; }
};
struct Pool_140548960 : SparseSet_140568890 {};
struct Pool_140594A90 : SparseSet_140568890 {};
struct Registry_140548960
{
    Pool_140548960& Assure(); // 0x0000000140548960
};
struct Registry_140594A90
{
    Pool_140594A90& Assure(); // 0x0000000140594A90
};

struct RefCount_140568890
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
struct Weak_140568890 { void* pObject; RefCount_140568890* pRefCount; };
struct Strong_140568890
{
    void* pObject;
    RefCount_140568890* pRefCount;
    explicit Strong_140568890(const Weak_140568890& tWeak) : pObject(tWeak.pObject), pRefCount(tWeak.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
};

struct View_140568890
{
    Pool_140594A90* pSecond;        // 0x00
    Pool_140548960* pFirst;         // 0x08
    char tFilter;                   // 0x10
    const SparseSet_140568890* pLeading;   // 0x18
};
struct Visitor_140568890
{
    void* pRegistry;
    void* pOwner;
    Strong_140568890 tTarget;
};
void sub_00000001405947C0(View_140568890* pView, Visitor_140568890* pVisitor); // 0x1405947C0

// 0x140568890
void sub_0000000140568890(void* pOwner, void* pRegistry, Weak_140568890* pTarget)
{
    Pool_140548960& tFirst = static_cast<Registry_140548960*>(pRegistry)->Assure();
    Pool_140594A90& tSecond = static_cast<Registry_140594A90*>(pRegistry)->Assure();
    View_140568890 tView;
    tView.pSecond = &tSecond;
    tView.pFirst = &tFirst;
    tView.pLeading = (std::max)({ static_cast<const SparseSet_140568890*>(&tFirst), static_cast<const SparseSet_140568890*>(&tSecond) },
                                [](const SparseSet_140568890* pLhs, const SparseSet_140568890* pRhs) { const unsigned long long nLhs = pLhs->size(); return pRhs->size() < nLhs; });
    Visitor_140568890 tVisitor = { pRegistry, pOwner, Strong_140568890(*pTarget) };
    sub_00000001405947C0(&tView, &tVisitor);
}
