// 0x00000001409BC5C0  binds a resource table to a slot: flushes pending state if any, hands the device the slot and
// the table's handle, then registers every live resource in the table with the tracker.

struct Resource_1409BC690
{
    void* pVtable;
    void* pData;
};

void sub_00000001409C4B20(char* pThis);   // 0x00000001409C4B20
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

struct DeviceVtbl_1409BC5C0
{
    void* apSlots[0x100 / 8];
    void (*pfnBindTable)(struct Device_1409BC5C0* pThis, unsigned int nSlot, void* pHandle);   // 0x100
};
struct Device_1409BC5C0
{
    DeviceVtbl_1409BC5C0* pVtbl;
};

struct Table_1409BC5C0
{
    char pad00[0x20];
    void* pHandle;                    // 0x20
    char pad28[0x08];
    unsigned int nResources;          // 0x30
    char pad34[0x48 - 0x34];
    Resource_1409BC690** ppResources; // 0x48
};

struct Context_1409BC5C0
{
    char pad00[0x30];
    Device_1409BC5C0* pDevice;    // 0x30
    char pad38[0x40 - 0x38];
    void* pPending;               // 0x40
    char pad48[0x58 - 0x48];
    void* pTracker;               // 0x58
};

// 0x00000001409BC5C0
void sub_00000001409BC5C0(Context_1409BC5C0* pContext, unsigned int nSlot, Table_1409BC5C0* pTable)
{
    if (pContext->pPending)
        sub_00000001409C4B20((char*)pContext);
    pContext->pDevice->pVtbl->pfnBindTable(pContext->pDevice, nSlot, pTable->pHandle);
    for (unsigned int i = 0; i < pTable->nResources; ++i)
    {
        Resource_1409BC690* pResource = pTable->ppResources[i];
        if (pResource && pResource->pData)
            sub_00000001409ABE20(pContext->pTracker, pResource);
    }
}
