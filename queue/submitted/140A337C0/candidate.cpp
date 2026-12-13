struct Device_140A337C0;

struct DeviceVtbl_140A337C0
{
    void* pSlots[0x30];
    void (*pfnSubmit)(Device_140A337C0* pDevice, void* pData, void* pContext, int nFlags, void* pExtra);   // 0x180
};

struct Device_140A337C0
{
    DeviceVtbl_140A337C0* pVtbl;            // 0x00
};

struct Source_140A337C0
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
};

struct Object_140A337C0
{
    char pad00[0x30];
    Device_140A337C0* pDevice;              // 0x30
    void* p38;                              // 0x38
    void* pPending;                         // 0x40
};

void sub_0000000140A38BA0(void* pObject);   // 0x0000000140A38BA0

// Flushes anything pending, then hands the source's data to the device.
// 0x0000000140A337C0
void sub_0000000140A337C0(Object_140A337C0* pObject, Source_140A337C0* pSource, void* pContext)
{
    if (pObject->pPending)
    {
        sub_0000000140A38BA0(pObject);
    }

    pObject->pDevice->pVtbl->pfnSubmit(pObject->pDevice, pSource->pData, pContext, 0, 0);
}
