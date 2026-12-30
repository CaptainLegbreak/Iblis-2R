#include <intrin.h>
#include <atomic>
struct __declspec(novtable) RefObject_1407852E0
{
    virtual void Slot0(int n);              // 0x00
    virtual void Destroy();                 // 0x08
    std::atomic<int> nRefs;                 // 0x08
};
__forceinline void AddRef_1407852E0(RefObject_1407852E0* p) { if (p) ++p->nRefs; }
__forceinline void Release_1407852E0(RefObject_1407852E0* p) { if (p && p->nRefs-- == 1) p->Destroy(); }
struct Ref_1407852E0
{
    RefObject_1407852E0* p;

    __forceinline Ref_1407852E0() : p(nullptr) {}
    __forceinline ~Ref_1407852E0() { Release_1407852E0(p); }
    __forceinline bool operator==(const Ref_1407852E0& t) const { return p == t.p; }
    __forceinline void Take(RefObject_1407852E0* pNew)
    {
        AddRef_1407852E0(pNew);
        RefObject_1407852E0* const pOld = p;
        p = pNew;
        Release_1407852E0(pOld);
    }
    __forceinline void Clear()
    {
        RefObject_1407852E0* const pOld = p;
        if (pOld)
        {
            p = nullptr;
            Release_1407852E0(pOld);
        }
    }
    __forceinline void operator=(const Ref_1407852E0& t)
    {
        RefObject_1407852E0* const pNew = t.p;
        if (pNew != p)
        {
            AddRef_1407852E0(pNew);
            RefObject_1407852E0* const pOld = p;
            p = pNew;
            Release_1407852E0(pOld);
        }
    }
};

struct RefCounted_140778900;
void sub_0000000140785220(char* pObject, RefCounted_140778900** ppItem);   // 0x0000000140785220
void sub_00000001407850B0(char* pObject, RefCounted_140778900** ppItem);   // 0x00000001407850B0
template <class T>
struct Handler_1407852E0
{
    long long nOffset;                      // 0x00
    T pfn;                                  // 0x08

    __forceinline bool Set() const { return nOffset != 0 || pfn != nullptr; }
    __forceinline char* This(char* p) const { return p + nOffset; }
    __forceinline T Get() const { return pfn; }
};
typedef bool (*ChangedFn_1407852E0)(char* pThis);
typedef bool (*ChangedFromFn_1407852E0)(char* pThis, const Ref_1407852E0& tOld);
typedef bool (*MayChangeFn_1407852E0)(char* pThis, const Ref_1407852E0& tNew, int n);
__forceinline bool Changed_1407852E0(const Handler_1407852E0<ChangedFn_1407852E0>& t, char* p)
{
    char* const pThis = p + t.nOffset;
    const ChangedFn_1407852E0 pfn = t.pfn;
    return pfn(pThis);
}
__forceinline bool ChangedFrom_1407852E0(const Handler_1407852E0<ChangedFromFn_1407852E0>& t, char* p, const Ref_1407852E0& tOld)
{
    char* const pThis = p + t.nOffset;
    const ChangedFromFn_1407852E0 pfn = t.pfn;
    return pfn(pThis, tOld);
}
__forceinline bool MayChange_1407852E0(const Handler_1407852E0<MayChangeFn_1407852E0>& t, char* p, const Ref_1407852E0& tNew)
{
    char* const pThis = p + t.nOffset;
    const MayChangeFn_1407852E0 pfn = t.pfn;
    return pfn(pThis, tNew, 0);
}
struct Hooks_1407852E0
{
    int n00, n04;
    Handler_1407852E0<ChangedFn_1407852E0> tChanged;                      // 0x08
    Handler_1407852E0<ChangedFromFn_1407852E0> tChangedFrom;   // 0x18
    Handler_1407852E0<MayChangeFn_1407852E0> tMayChange;   // 0x28
};
struct Target_1407852E0
{
    char* pObject;                          // 0x00
    void* p08;
    const Hooks_1407852E0* pHooks;                  // 0x10
};
__forceinline void Change_1407852E0(char* const& pObject, Ref_1407852E0& tItem, const Ref_1407852E0& tNew)
{
    sub_0000000140785220(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
    tItem = tNew;
    sub_00000001407850B0(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
}
__forceinline void Restore_1407852E0(char* const& pObject, Ref_1407852E0& tItem, const Ref_1407852E0& tOld)
{
    sub_0000000140785220(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
    if (tItem.p != tOld.p)
        tItem.Take(tOld.p);
    sub_00000001407850B0(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
}
__forceinline void Restore_1407852E0(char* const& pObject, Ref_1407852E0& tItem, RefObject_1407852E0* pOld)
{
    sub_0000000140785220(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
    if (pOld != tItem.p)
        tItem.Take(pOld);
    sub_00000001407850B0(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
}
__forceinline void Change_1407852E0(char* const& pObject, Ref_1407852E0& tItem, RefObject_1407852E0* const& pOld)
{
    sub_0000000140785220(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
    if (pOld != tItem.p)
        tItem.Take(pOld);
    sub_00000001407850B0(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
}
__forceinline void Restore2_1407852E0(char* const& pObject, Ref_1407852E0& tItem, const Ref_1407852E0& tOld)
{
    sub_0000000140785220(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
    if (!(tItem == tOld))
        tItem.Take(tOld.p);
    sub_00000001407850B0(pObject, reinterpret_cast<RefCounted_140778900**>(&tItem));
}
// Changes a reference that an object holds, asking the object first and telling it after; put back when it objects then.
// 0x00000001407852E0
bool sub_00000001407852E0(const Ref_1407852E0& tNew, Ref_1407852E0& tItem, const Target_1407852E0& tTarget)
{
    const Hooks_1407852E0* const pHooks = tTarget.pHooks;
    if (pHooks->tMayChange.Set() && !MayChange_1407852E0(pHooks->tMayChange, tTarget.pObject, tNew))
        return false;
    Ref_1407852E0 tOld;
    const bool bTell = pHooks->tChangedFrom.Set() || pHooks->tChanged.Set();
    if (bTell)
        tOld = tItem;
    Change_1407852E0(tTarget.pObject, tItem, tNew);
    if (bTell)
    {
        if ((pHooks->tChangedFrom.Set() && !ChangedFrom_1407852E0(pHooks->tChangedFrom, tTarget.pObject, tOld))
            || (pHooks->tChanged.Set() && !Changed_1407852E0(pHooks->tChanged, tTarget.pObject)))
        {
            Change_1407852E0(tTarget.pObject, tItem, tOld.p);
            return false;
        }
    }
    return true;
}
