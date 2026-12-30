#include <atomic>
#include <intrin.h>

// std::shared_ptr control block.
struct RefCount_1408B6CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                    // 0x08
    std::atomic<int> nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange((long*)&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    __forceinline bool AddRefIfUsedInner()
    {
        int nCount = nUses;
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                DeleteThis();
        }
    }
    __forceinline void ReleaseInner()
    {
        if (nUses-- == 1)
        {
            Destroy();
            if (nWeaks-- == 1)
                DeleteThis();
        }
    }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
enum class Entity : unsigned int {};
struct Registry_140511810;
struct Component_1404DD8A0
{
    char pad00[0x20];
    bool bHidden;                           // 0x20
};
Component_1404DD8A0* sub_00000001404DD8A0(Registry_140511810* pRegistry, Entity nEntity);   // 0x00000001404DD8A0
struct Target_1408B6CE0
{
    char pad00[0x38];
    bool bShown;                            // 0x38
};
struct WeakTarget_1408B6CE0
{
    Target_1408B6CE0* pObject;
    RefCount_1408B6CE0* pRefCount;
};
struct Owner_1408B6CE0
{
    char pad00[0x40];
    WeakTarget_1408B6CE0* pTargets;                // 0x40
    unsigned long long nTargets;            // 0x48
};
struct Strong_1408B6CE0
{
    Owner_1408B6CE0* pObject;
    RefCount_1408B6CE0* pRefCount;
    __forceinline Strong_1408B6CE0() : pObject(nullptr), pRefCount(nullptr) {}
    __forceinline ~Strong_1408B6CE0()
    {
        RefCount_1408B6CE0* const p = pRefCount;
        if (p)
            p->Release();
    }
};
struct Weak_1408B6CE0
{
    Owner_1408B6CE0* pObject;
    RefCount_1408B6CE0* pRefCount;
    __forceinline Strong_1408B6CE0 Lock() const
    {
        Strong_1408B6CE0 t;
        t.pRefCount = pRefCount;
        if (t.pRefCount)
        {
            if (t.pRefCount->AddRefIfUsed())
                t.pObject = pObject;
            else
                t.pRefCount = nullptr;
        }
        return t;
    }
};
// What a weak reference points at, held while it is used: nothing if its last use is gone.
struct Held_1408B6CE0
{
    Target_1408B6CE0* pObject;
    RefCount_1408B6CE0* pRefCount;
    __forceinline Held_1408B6CE0(const WeakTarget_1408B6CE0& tWeak) : pObject(tWeak.pObject), pRefCount(tWeak.pRefCount)
    {
        if (pRefCount && !pRefCount->AddRefIfUsedInner())
            pObject = nullptr;
    }
    __forceinline ~Held_1408B6CE0()
    {
        if (pRefCount)
            pRefCount->ReleaseInner();
    }
};
__forceinline bool GetShown(const Owner_1408B6CE0* pOwner, bool& bOut)
{
    if (pOwner->nTargets > 0)
    {
        const Held_1408B6CE0 tTarget(*pOwner->pTargets);
        bOut = tTarget.pObject->bShown;
        return true;
    }
    return false;
}

__forceinline bool Read(const Weak_1408B6CE0* pWeak, bool& bShown)
{
    const Strong_1408B6CE0 tOwner = pWeak->Lock();
    return GetShown(tOwner.pObject, bShown);
}
inline Component_1404DD8A0* GetComponent(void* pRegistry, Entity nEntity)
{
    return sub_00000001404DD8A0(static_cast<Registry_140511810*>(pRegistry), nEntity);
}

// Hides or shows the entity's part as the owner's first target says.
// 0x00000001408B6CE0
void sub_00000001408B6CE0(void* pUnused, const Weak_1408B6CE0* pWeak, Entity nEntity)
{
    Component_1404DD8A0* pComponent = GetComponent(sub_000000014066B4D0(), nEntity);
    if (!pComponent)
        return;
    bool bShown = false;
    if (Read(pWeak, bShown))
        pComponent->bHidden = !bShown;
}
