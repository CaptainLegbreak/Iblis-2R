struct Counter_140D5FAF0
{
    char _unk0x00[0x08];
    int nCount;                             // 0x08
};

struct Device_140D5FAF0 { char _unk0x00[0x40]; void* pContext; };                 // 0x40
struct Owner_140D5FAF0 { char _unk0x000[0x138]; Device_140D5FAF0* pDevice; };    // 0x138

struct Object_140D5FAF0
{
    char _unk0x000[0x20];
    Counter_140D5FAF0* pCounter;            // 0x020
    Owner_140D5FAF0* pOwner;                // 0x028
    char _unk0x030[0x54 - 0x30];
    int n54;                                // 0x054
    char _unk0x058[0x258 - 0x58];
    void* pHandle;                          // 0x258
};

int sub_0000000140D1AF40(void* pHandle, void* p2, void* p3);   // 0x0000000140D1AF40
int sub_0000000140D1A5E0(void* pContext, void* pHandle, void* p3, void* p4, void* p5);   // 0x0000000140D1A5E0

// Resets +0x54, bumps the counter, then runs the two steps on the handle; returns the first non-zero result.
// 0x0000000140D5FAF0
int sub_0000000140D5FAF0(Object_140D5FAF0* pThis)
{
    pThis->n54 = 0;
    if (pThis->pCounter)
        ++pThis->pCounter->nCount;
    if (pThis->pHandle)
    {
        int nResult = sub_0000000140D1AF40(pThis->pHandle, 0, 0);
        if (nResult)
            return nResult;
        nResult = sub_0000000140D1A5E0(pThis->pOwner->pDevice->pContext, pThis->pHandle, 0, 0, 0);
        if (nResult)
            return nResult;
    }
    return 0;
}
