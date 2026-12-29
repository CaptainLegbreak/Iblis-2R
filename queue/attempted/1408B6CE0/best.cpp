extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// std::shared_ptr control block.
struct RefCount_1408B6CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
    __forceinline bool AddRefIfUsedInner()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const long n = _InterlockedExchangeAdd(&nWeaks, -1);
            if (n - 1 == 0)
                DeleteThis();
        }
    }
    __forceinline void ReleaseInner()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0
enum class Entity : unsigned int {};
struct Registry_140511600;
struct Component_1404DD8A0
{
    char pad00[0x20];
    bool bHidden;                           // 0x20
};
Component_1404DD8A0* sub_00000001404DD8A0(Registry_140511600* pRegistry, Entity nEntity);   // 0x00000001404DD8A0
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
    __forceinline ~Strong_1408B6CE0() { RefCount_1408B6CE0* p = pRefCount; if (p) p->Release(); }
};
struct Weak_1408B6CE0
{
    Owner_1408B6CE0* pObject;
    RefCount_1408B6CE0* pRefCount;
    __forceinline Strong_1408B6CE0 Lock() const
    {
        Strong_1408B6CE0 t;
        t.pRefCount = pRefCount; if (t.pRefCount) { if (t.pRefCount->AddRefIfUsed()) t.pObject = pObject; else t.pRefCount = nullptr; }
        return t;
    }
};
__forceinline bool GetShown(const Owner_1408B6CE0* pOwner, bool& bOut)
{
    if (pOwner->nTargets > 0)
    {
        bool b;
        WeakTarget_1408B6CE0* pWeak = pOwner->pTargets;
        Target_1408B6CE0* pTarget = pWeak->pObject;
        RefCount_1408B6CE0* pRefCount = pWeak->pRefCount;
        if (pRefCount)
        {
            Target_1408B6CE0* pNull = nullptr;
            long nCount = pRefCount->nUses;
            while (nCount != 0)
            {
                const long nOld = _InterlockedCompareExchange(&pRefCount->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                {
                    b = pTarget->bShown;
                    goto locked;
                }
                nCount = nOld;
            }
            b = static_cast<bool>(*reinterpret_cast<const signed char*>(0x38));
        locked:
            pRefCount->ReleaseInner();
        }
        else
            b = pTarget->bShown;
        ;
        bOut = b;
        return true;
    }
    return false;
}

__forceinline bool Read(const Weak_1408B6CE0* pWeak, bool& bShown) { const Strong_1408B6CE0 tOwner = pWeak->Lock(); return GetShown(tOwner.pObject, bShown); }

// Hides or shows the entity's part as the owner's first target says.
// 0x00000001408B6CE0
void sub_00000001408B6CE0(void* pUnused, const Weak_1408B6CE0* pWeak, Entity nEntity)
{
    Component_1404DD8A0* pComponent = sub_00000001404DD8A0(static_cast<Registry_140511600*>(sub_000000014066B4D0()), nEntity);
    if (!pComponent)
        return;
    bool bShown = false;
    bool bFound; { const Strong_1408B6CE0 tOwner = pWeak->Lock(); bFound = GetShown(tOwner.pObject, bShown); } if (bFound)
        pComponent->bHidden = !bShown;
}
