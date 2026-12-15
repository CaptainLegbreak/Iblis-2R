struct Counter_140D5C2C0
{
    void* p00;                               // 0x00
    int volatile nUses;                            // 0x08
};

struct Data_140D5C2C0
{
    void* pSource;                           // 0x00
    char pad08[0x24];
    int nValue;                              // 0x2C
};

struct Target_140D5C2C0
{
    void* p00;                               // 0x00
    Counter_140D5C2C0* pCounter;             // 0x08
    Data_140D5C2C0* pData;                   // 0x10
};

struct Handle_140D5C2C0
{
    Target_140D5C2C0* pTarget;               // 0x00

    // Whether the target is gone: no counter, or no uses left.
    bool IsExpired() const
    {
        Counter_140D5C2C0* pCounter = pTarget->pCounter;
        return pCounter ? pCounter->nUses == 0 : true;
    }
};

struct Owner_140D5C2C0;
struct Owner_140D5C2C0_VTable
{
    void* unk0x000[0x1B0 / 8];
    bool (*IsLive)(Owner_140D5C2C0* pThis, Handle_140D5C2C0* pHandle);   // 0x1B0
};

struct Owner_140D5C2C0
{
    Owner_140D5C2C0_VTable* vtbl;            // 0x00
};

int sub_0000000140D815E0(void* pSource, int* pValue);   // 0x0000000140D815E0

// Reads the value at 0x2C of a live handle's data: the cached value when the owner says the handle isn't live,
// otherwise a fresh read through 0x140D815E0 that also refreshes the cache. False for an expired handle.
// 0x0000000140D5C2C0
bool sub_0000000140D5C2C0(Owner_140D5C2C0* pOwner, Handle_140D5C2C0* pHandle, int* pValue)
{
    if (!pHandle->pTarget || pHandle->IsExpired())
        return false;
    Data_140D5C2C0* pData = pHandle->pTarget->pData;
    if (!pData)
        return false;
    if (!pOwner->vtbl->IsLive(pOwner, pHandle))
    {
        *pValue = pData->nValue;
        return true;
    }
    int nResult = sub_0000000140D815E0(pData->pSource, pValue);
    if (nResult == 0)
        pData->nValue = *pValue;
    return nResult == 0;
}
