struct Owner_140B325F0
{
    void sub_0000000140B325F0(char* pMemory);   // 0x0000000140B325F0
};

struct Device_140B4C4F0
{
    char _unk000[0x890];
    char tHeap[0x10];       // 0x890
};

struct Request_140B4C6C0;
typedef void (*Callback_140B4C4F0)(void* pContext, Device_140B4C4F0* pDevice, void* pUser);

struct Request_140B4C6C0
{
    void* _unk00[2];                // 0x00
    Device_140B4C4F0* pDevice;      // 0x10
    void* pUser;                    // 0x18
    Callback_140B4C4F0 pfnDone;     // 0x20
    void* pContext;                 // 0x28
    unsigned char nResult;          // 0x30
    unsigned char bFlag;            // 0x31
    char _unk32[0x0e];              // 0x32
    unsigned char nState;           // 0x40
    char _unk41[0x37];              // 0x41
    void* pBufferA;                 // 0x78
    void* _unk80;                   // 0x80
    void* pBufferB;                 // 0x88
};

// 0x0000000140B4C4F0
void sub_0000000140B4C4F0(Request_140B4C6C0* pThis, unsigned char nResult)
{
    pThis->nState = 3;
    if (pThis->pBufferA)
    {
        ((Owner_140B325F0*)(pThis->pDevice->tHeap))->sub_0000000140B325F0((char*)pThis->pBufferA);
        pThis->pBufferA = 0;
    }
    if (pThis->pBufferB)
    {
        ((Owner_140B325F0*)(pThis->pDevice->tHeap))->sub_0000000140B325F0((char*)pThis->pBufferB);
        pThis->pBufferB = 0;
    }
    pThis->nResult = nResult;
    pThis->bFlag = 0;
    if (pThis->pfnDone)
        pThis->pfnDone(pThis->pContext, pThis->pDevice, pThis->pUser);
}
