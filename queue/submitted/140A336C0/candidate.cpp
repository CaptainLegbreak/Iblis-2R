struct Device_140A336C0;

struct DeviceVtbl_140A336C0
{
    void* pSlots[0x32];
    void (*pfnCopy)(Device_140A336C0* pDevice, void* pDest, void* pSource, void* pData, void* pRegion, int nFlags, void* pExtra);   // 0x190
};

struct Device_140A336C0
{
    DeviceVtbl_140A336C0* pVtbl;            // 0x00
};

struct Region_140A336C0
{
    unsigned char aData[0x10];
};

struct Desc_140A336C0
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
    void* pSource;                          // 0x10
    void* p18;                              // 0x18
    void* pDest;                            // 0x20
    void* p28;                              // 0x28
    unsigned char nType;                    // 0x30
};

struct Object_140A336C0
{
    char pad00[0x30];
    Device_140A336C0* pDevice;              // 0x30
    void* p38;                              // 0x38
    void* pPending;                         // 0x40
};

void sub_0000000140A38BA0(void* pObject);   // 0x0000000140A38BA0
void* sub_0000000140A36900(unsigned char nType, void* pArg, Region_140A336C0* pRegion);   // 0x0000000140A36900

// Flushes anything pending, then builds the region and hands the copy to the device.
// 0x0000000140A336C0
void sub_0000000140A336C0(Object_140A336C0* pObject, Desc_140A336C0* pDesc, void* pArg)
{
    if (pObject->pPending)
    {
        sub_0000000140A38BA0(pObject);
    }

    Region_140A336C0 tRegion;
    void* pRegion = sub_0000000140A36900(pDesc->nType, pArg, &tRegion);
    pObject->pDevice->pVtbl->pfnCopy(pObject->pDevice, pDesc->pDest, pDesc->pSource, pDesc->pData, pRegion, 0, 0);
}
