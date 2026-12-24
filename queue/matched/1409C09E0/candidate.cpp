struct Device_1409C09E0;

struct DeviceVtbl_1409C09E0
{
    void* pSlots[0x31];
    void (*pfnCopy)(Device_1409C09E0* pDevice, void* pDest, void* pSource, void* pData, void* pRegion, int nFlags, void* pExtra);   // 0x188
};

struct Device_1409C09E0
{
    DeviceVtbl_1409C09E0* pVtbl;            // 0x00
};

struct Region_1409C09E0
{
    unsigned char aData[0x10];
};

struct Desc_1409C09E0
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
    void* pSource;                          // 0x10
    void* p18;                              // 0x18
    void* pDest;                            // 0x20
    void* p28;                              // 0x28
    unsigned char nType;                    // 0x30
};

struct Object_1409C09E0
{
    char pad00[0x30];
    Device_1409C09E0* pDevice;              // 0x30
    void* p38;                              // 0x38
    void* pPending;                         // 0x40
};

void sub_00000001409C5EB0(void* pObject);   // 0x00000001409C5EB0
int* sub_00000001409C3C80(unsigned char nKind, int* pOperands, int* pReversed);   // 0x00000001409C3C80

// Flushes anything pending, then builds the region and hands the copy to the device.
// 0x00000001409C09E0
void sub_00000001409C09E0(Object_1409C09E0* pObject, Desc_1409C09E0* pDesc, void* pArg)
{
    if (pObject->pPending)
    {
        sub_00000001409C5EB0(pObject);
    }

    Region_1409C09E0 tRegion;
    void* pRegion = ((void*)sub_00000001409C3C80(pDesc->nType, (int*)pArg, (int*)&tRegion));
    pObject->pDevice->pVtbl->pfnCopy(pObject->pDevice, pDesc->pDest, pDesc->pSource, pDesc->pData, pRegion, 0, 0);
}
