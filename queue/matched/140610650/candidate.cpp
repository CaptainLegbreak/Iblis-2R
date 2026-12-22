extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// std::shared_ptr control block.
struct RefCount_140610650
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void ReleaseLast()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

void* sub_00000001406DB100();   // 0x00000001406DB100

enum class Entity : unsigned int {};
struct Component_14054BED0
{
    char aData[0x10];
};
struct Registry_140580010;
Component_14054BED0* sub_000000014054BED0(Registry_140580010* pRegistry, Entity nEntity);   // 0x000000014054BED0
int sub_00000001400744E0(void* pHandle);   // 0x00000001400744E0
struct Registry_1400D4F90;
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90
void sub_00000001400D7F50(Registry_1400D4F90* pState, unsigned int nHandle, int nValue, int nFlags);   // 0x00000001400D7F50

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Target_140610650
{
    char pad00[0x38];
    int nValue;                             // 0x38
};
struct StrongRef_140610650
{
    Target_140610650* pObject;
    RefCount_140610650* pRefCount;
    __forceinline ~StrongRef_140610650()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct WeakRef_140610650
{
    Target_140610650* pObject;
    RefCount_140610650* pRefCount;
    __forceinline StrongRef_140610650 Lock() const
    {
        StrongRef_140610650 tStrong;
        tStrong.pRefCount = pRefCount;
        tStrong.pObject = (!pRefCount || pRefCount->AddRefIfUsed()) ? pObject : nullptr;
        return tStrong;
    }
};
struct Owner_140610650
{
    char pad00[0x40];
    WeakRef_140610650* pTargets;            // 0x40
    unsigned long long nTargets;            // 0x48
};

struct OwnerRef_140610650
{
    Owner_140610650* pObject;
    RefCount_140610650* pRefCount;
    __forceinline Owner_140610650* operator->() const { return pObject; }
    __forceinline ~OwnerRef_140610650()
    {
        if (pRefCount)
            pRefCount->ReleaseLast();
    }
};

// When the feature flag is set, reads the value of the owner's first target (through its weak reference; an expired
// target is read through a null pointer, as the original does) and passes it with the entity's handle to the registry.
// 0x0000000140610650
void sub_0000000140610650(OwnerRef_140610650 pOwner, Entity nEntity)
{
    if (g_0000000141EBE4B7)
    {
    void* pRegistry = sub_00000001406DB100();
    if (pOwner->nTargets > 0)
    {
        WeakRef_140610650* pWeak = pOwner->pTargets;
        Target_140610650* pTarget = pWeak->pObject;
        RefCount_140610650* pRefCount = pWeak->pRefCount;
        int nValue;
        if (pRefCount)
        {
            Target_140610650* pNull = nullptr;
            long nCount = pRefCount->nUses;
            while (nCount != 0)
            {
                long nOld = _InterlockedCompareExchange(&pRefCount->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                {
                    nValue = pTarget->nValue;
                    pRefCount->Release();
                    goto locked;
                }
                nCount = nOld;
            }
            nValue = pNull->nValue;
            pRefCount->Release();
        locked:;
        }
        else
            nValue = pTarget->nValue;
        Component_14054BED0* pComponent = sub_000000014054BED0((Registry_140580010*)pRegistry, nEntity);
        if (pComponent)
        {
            unsigned int nHandle = sub_00000001400744E0(*(void**)(pComponent->aData + 8));
            if (nHandle != -1)
            {
                Registry_1400D4F90* pState = sub_00000001400D4F90();
                sub_00000001400D7F50(pState, nHandle, nValue, -1);
            }
        }
    }
    }
}
