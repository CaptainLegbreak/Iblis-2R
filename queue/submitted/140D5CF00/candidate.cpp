struct Counter_0000000140D5CF00
{
    void* pVtbl;                            // 0x00
    volatile long nUses;                    // 0x08
};

struct Target_0000000140D5CF00
{
    void* pVtbl;                            // 0x00
    Counter_0000000140D5CF00* pCounter;     // 0x08
};

struct Handle_0000000140D5CF00
{
    Target_0000000140D5CF00* pTarget;       // 0x00

    bool IsExpired() const
    {
        return pTarget->pCounter ? pTarget->pCounter->nUses == 0 : true;
    }
};

struct Info_0000000140D5CF00
{
    float values[8];                        // 0x00
};

struct Source_0000000140D5CF00;

struct SourceVtbl_0000000140D5CF00
{
    void* slots[0x2A0 / 8];
    bool (*GetInfo)(Source_0000000140D5CF00* pThis, Handle_0000000140D5CF00* pHandle, Info_0000000140D5CF00* pInfo);   // 0x2A0
};

struct Source_0000000140D5CF00
{
    SourceVtbl_0000000140D5CF00* pVtbl;     // 0x00
};

// Reads the fourth info value for a live handle.
// 0x0000000140D5CF00
bool sub_0000000140D5CF00(Source_0000000140D5CF00* pSource, Handle_0000000140D5CF00* pHandle, float* pValue)
{
    if (!pHandle->pTarget || pHandle->IsExpired())
        return false;
    Info_0000000140D5CF00 info;
    if (!pSource->pVtbl->GetInfo(pSource, pHandle, &info))
        return false;
    *pValue = info.values[3];
    return true;
}
