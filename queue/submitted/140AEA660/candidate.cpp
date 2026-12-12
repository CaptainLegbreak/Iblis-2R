// Forwards to the interface's full overload (vtable slot 18) with its extra flag cleared.

struct Device;
typedef int (*SubmitFn)(Device* pThis, void* pA, void* pB, void* pC, int nFlags, void* pD);

struct DeviceVtbl
{
    void* apSlots[18];
    SubmitFn pfnSubmit;
};

struct Device
{
    DeviceVtbl* pVtbl;
};

// 0x0000000140AEA660
int sub_0000000140AEA660(Device* pDevice, void* pA, void* pB, void* pC, void* pD)
{
    SubmitFn pfnSubmit = pDevice->pVtbl->pfnSubmit;
    return pfnSubmit(pDevice, pA, pB, pC, 0, pD);
}
