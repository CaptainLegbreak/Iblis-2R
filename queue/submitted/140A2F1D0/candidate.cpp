// 0x0000000140A2F1D0  binds a resource table to a slot: flushes pending state if any, hands the device the slot and
// the table's handle, then registers every live resource in the table with the tracker.

struct Resource_140A2F2A0
{
    void* pVtable;
    void* pData;
};

void sub_0000000140A37810(char* pThis);   // 0x0000000140A37810
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pRef);   // 0x0000000140A1EA30

struct DeviceVtbl_140A2F1D0
{
    void* apSlots[0x100 / 8];
    void (*pfnBindTable)(struct Device_140A2F1D0* pThis, unsigned int nSlot, void* pHandle);   // 0x100
};
struct Device_140A2F1D0
{
    DeviceVtbl_140A2F1D0* pVtbl;
};

struct Table_140A2F1D0
{
    char pad00[0x20];
    void* pHandle;                    // 0x20
    char pad28[0x08];
    unsigned int nResources;          // 0x30
    char pad34[0x48 - 0x34];
    Resource_140A2F2A0** ppResources; // 0x48
};

struct Context_140A2F1D0
{
    char pad00[0x30];
    Device_140A2F1D0* pDevice;    // 0x30
    char pad38[0x40 - 0x38];
    void* pPending;               // 0x40
    char pad48[0x58 - 0x48];
    void* pTracker;               // 0x58
};

// 0x0000000140A2F1D0
void sub_0000000140A2F1D0(Context_140A2F1D0* pContext, unsigned int nSlot, Table_140A2F1D0* pTable)
{
    if (pContext->pPending)
        sub_0000000140A37810((char*)pContext);
    pContext->pDevice->pVtbl->pfnBindTable(pContext->pDevice, nSlot, pTable->pHandle);
    for (unsigned int i = 0; i < pTable->nResources; ++i)
    {
        Resource_140A2F2A0* pResource = pTable->ppResources[i];
        if (pResource && pResource->pData)
            sub_0000000140A1EA30(pContext->pTracker, pResource);
    }
}
