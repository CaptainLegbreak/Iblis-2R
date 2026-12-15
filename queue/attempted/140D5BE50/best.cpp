struct Counter_140D5BE50
{
    void* p00;                               // 0x00
    int volatile nUses;                            // 0x08
};

struct Data_140D5BE50
{
    void* pSource;                           // 0x00
    char pad08[0x14];
    int nValue;                              // 0x1C
};

struct Target_140D5BE50
{
    void* p00;                               // 0x00
    Counter_140D5BE50* pCounter;             // 0x08
    Data_140D5BE50* pData;                   // 0x10
};

struct Handle_140D5BE50
{
    Target_140D5BE50* pTarget;               // 0x00

    // Whether the target is gone: no counter, or no uses left.
    bool IsExpired() const
    {
        Counter_140D5BE50* pCounter = pTarget->pCounter;
        return pCounter ? pCounter->nUses == 0 : true;
    }
};

struct Owner_140D5BE50;
struct Owner_140D5BE50_VTable
{
    void* unk0x000[0x1B0 / 8];
    bool (*IsLive)(Owner_140D5BE50* pThis, Handle_140D5BE50* pHandle);   // 0x1B0
};

struct Owner_140D5BE50
{
    Owner_140D5BE50_VTable* vtbl;            // 0x00
};

int sub_0000000140D7FCF0(void* pSource, int* pValue);   // 0x0000000140D7FCF0

// Reads the value at 0x1C of a live handle's data: the cached value when the owner says the handle isn't live,
// otherwise a fresh read through 0x140D7FCF0 that also refreshes the cache. False for an expired handle.
// 0x0000000140D5BE50
bool sub_0000000140D5BE50(Owner_140D5BE50* pOwner, Handle_140D5BE50* pHandle, int* pValue)
{
    if (!pHandle->pTarget || pHandle->IsExpired())
        return false;
    Data_140D5BE50* pData = pHandle->pTarget->pData;
    if (!pData)
        return false;
    if (!pOwner->vtbl->IsLive(pOwner, pHandle))
    {
        *pValue = pData->nValue;
        return true;
    }
    int nResult = sub_0000000140D7FCF0(pData->pSource, pValue);
    if (nResult == 0)
        pData->nValue = *pValue;
    return nResult == 0;
}
