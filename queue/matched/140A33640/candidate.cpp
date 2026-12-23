struct Device_140A33640;

struct DeviceVtbl_140A33640
{
    void* pSlots[0x31];
    void (*pfnCopy)(Device_140A33640* pDevice, void* pDest, void* pSource, void* pData, void* pRegion, int nFlags, void* pExtra);   // 0x188
};

struct Device_140A33640
{
    DeviceVtbl_140A33640* pVtbl;            // 0x00
};

struct Region_140A33640
{
    unsigned char aData[0x10];
};

struct Desc_140A33640
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
    void* pSource;                          // 0x10
    void* p18;                              // 0x18
    void* pDest;                            // 0x20
    void* p28;                              // 0x28
    unsigned char nType;                    // 0x30
};

struct Object_140A33640
{
    char pad00[0x30];
    Device_140A33640* pDevice;              // 0x30
    void* p38;                              // 0x38
    void* pPending;                         // 0x40
};

void sub_0000000140A38BA0(void* pObject);   // 0x0000000140A38BA0
int* sub_0000000140A36970(unsigned char nKind, int* pOperands, int* pReversed);   // 0x0000000140A36970

// Flushes anything pending, then builds the region and hands the copy to the device.
// 0x0000000140A33640
void sub_0000000140A33640(Object_140A33640* pObject, Desc_140A33640* pDesc, void* pArg)
{
    if (pObject->pPending)
    {
        sub_0000000140A38BA0(pObject);
    }

    Region_140A33640 tRegion;
    void* pRegion = ((void*)sub_0000000140A36970(pDesc->nType, (int*)pArg, (int*)&tRegion));
    pObject->pDevice->pVtbl->pfnCopy(pObject->pDevice, pDesc->pDest, pDesc->pSource, pDesc->pData, pRegion, 0, 0);
}
