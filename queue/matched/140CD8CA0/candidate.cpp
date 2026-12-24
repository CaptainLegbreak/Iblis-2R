struct Counter_0000000140CD8CA0
{
    void* pVtbl;                            // 0x00
    volatile long nUses;                    // 0x08
};

struct Target_0000000140CD8CA0
{
    void* pVtbl;                            // 0x00
    Counter_0000000140CD8CA0* pCounter;     // 0x08
};

struct Handle_0000000140CD8CA0
{
    Target_0000000140CD8CA0* pTarget;       // 0x00

    bool IsExpired() const
    {
        return pTarget->pCounter ? pTarget->pCounter->nUses == 0 : true;
    }
};

struct Info_0000000140CD8CA0
{
    float values[8];                        // 0x00
};

struct Source_0000000140CD8CA0;

struct SourceVtbl_0000000140CD8CA0
{
    void* slots[0x2A0 / 8];
    bool (*GetInfo)(Source_0000000140CD8CA0* pThis, Handle_0000000140CD8CA0* pHandle, Info_0000000140CD8CA0* pInfo);   // 0x2A0
};

struct Source_0000000140CD8CA0
{
    SourceVtbl_0000000140CD8CA0* pVtbl;     // 0x00
};

// Reads the fourth info value for a live handle.
// 0x0000000140CD8CA0
bool sub_0000000140CD8CA0(Source_0000000140CD8CA0* pSource, Handle_0000000140CD8CA0* pHandle, float* pValue)
{
    if (!pHandle->pTarget || pHandle->IsExpired())
        return false;
    Info_0000000140CD8CA0 info;
    if (!pSource->pVtbl->GetInfo(pSource, pHandle, &info))
        return false;
    *pValue = info.values[3];
    return true;
}
