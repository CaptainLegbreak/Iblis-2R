extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// std::shared_ptr control block.
struct RefCount_1405A1670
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
            nCount = nOld;
        }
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

void* sub_000000014066B4D0();   // 0x000000014066B4D0

enum class Entity : unsigned int {};
struct Component_1404DD630
{
    char aData[0x10];
};
struct Registry_140511600;
Component_1404DD630* sub_00000001404DD630(Registry_140511600* pRegistry, Entity nEntity);   // 0x00000001404DD630
extern int g_0000000141C79000[8];   // 0x0000000141C79000
// iblis: differs the same object, under the type this unit uses
struct Player_1405A1670
{
    int nUnitType;                          // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
};
// The player's place among the eight, -1 when it has none (0x00000001400677B0, inlined here).
__forceinline int CLIENT_GetPlayerSlot(const Player_1405A1670* pUnit)
{
    if (pUnit && pUnit->nUnitType == 0)
    {
        for (unsigned int i = 0; i < 8; ++i)
            if (g_0000000141C79000[i] == pUnit->nId)
                return i;
    }
    return -1;
}
struct Registry_1400BD800;
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
void sub_00000001400C0740(Registry_1400BD800* pState, unsigned int nHandle, int nValue, int nFlags);   // 0x00000001400C0740

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Target_1405A1670
{
    char pad00[0x38];
    int nValue;                             // 0x38
};
struct StrongRef_1405A1670
{
    Target_1405A1670* pObject;
    RefCount_1405A1670* pRefCount;
    __forceinline ~StrongRef_1405A1670()
    {
        if (pRefCount)
            pRefCount->Release();
    }
};
struct WeakRef_1405A1670
{
    Target_1405A1670* pObject;
    RefCount_1405A1670* pRefCount;
    __forceinline StrongRef_1405A1670 Lock() const
    {
        StrongRef_1405A1670 tStrong;
        tStrong.pRefCount = pRefCount;
        tStrong.pObject = (!pRefCount || pRefCount->AddRefIfUsed()) ? pObject : nullptr;
        return tStrong;
    }
};
struct Owner_1405A1670
{
    char pad00[0x40];
    WeakRef_1405A1670* pTargets;            // 0x40
    unsigned long long nTargets;            // 0x48
};

struct OwnerRef_1405A1670
{
    Owner_1405A1670* pObject;
    RefCount_1405A1670* pRefCount;
    __forceinline Owner_1405A1670* operator->() const { return pObject; }
    __forceinline ~OwnerRef_1405A1670()
    {
        if (pRefCount)
            pRefCount->ReleaseLast();
    }
};

// When the feature flag is set, reads the value of the owner's first target (through its weak reference; an expired
// target is read through a null pointer, as the original does) and passes it with the entity's handle to the registry.
// 0x00000001405A1670
void sub_00000001405A1670(OwnerRef_1405A1670 pOwner, Entity nEntity)
{
    if (g_0000000141DCF25F)
    {
    void* pRegistry = sub_000000014066B4D0();
    if (pOwner->nTargets > 0)
    {
        WeakRef_1405A1670* pWeak = pOwner->pTargets;
        Target_1405A1670* pTarget = pWeak->pObject;
        RefCount_1405A1670* pRefCount = pWeak->pRefCount;
        int nValue;
        if (pRefCount)
        {
            Target_1405A1670* pNull = nullptr;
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
        Component_1404DD630* pComponent = sub_00000001404DD630((Registry_140511600*)pRegistry, nEntity);
        if (pComponent)
        {
            unsigned int nHandle = CLIENT_GetPlayerSlot(*(Player_1405A1670**)(pComponent->aData + 8));
            if (nHandle != -1)
            {
                Registry_1400BD800* pState = sub_00000001400BD800();
                sub_00000001400C0740(pState, nHandle, nValue, -1);
            }
        }
    }
    }
}
