struct Owner_140AB8630
{
    void sub_0000000140AB8630(char* pMemory);   // 0x0000000140AB8630
};

struct Device_140AD2590
{
    char _unk000[0x890];
    char tHeap[0x10];       // 0x890
};

struct Request_140AD2760;
typedef void (*Callback_140AD2590)(void* pContext, Device_140AD2590* pDevice, void* pUser);

struct Request_140AD2760
{
    void* _unk00[2];                // 0x00
    Device_140AD2590* pDevice;      // 0x10
    void* pUser;                    // 0x18
    Callback_140AD2590 pfnDone;     // 0x20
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

// 0x0000000140AD2590
void sub_0000000140AD2590(Request_140AD2760* pThis, unsigned char nResult)
{
    pThis->nState = 3;
    if (pThis->pBufferA)
    {
        ((Owner_140AB8630*)(pThis->pDevice->tHeap))->sub_0000000140AB8630((char*)pThis->pBufferA);
        pThis->pBufferA = 0;
    }
    if (pThis->pBufferB)
    {
        ((Owner_140AB8630*)(pThis->pDevice->tHeap))->sub_0000000140AB8630((char*)pThis->pBufferB);
        pThis->pBufferB = 0;
    }
    pThis->nResult = nResult;
    pThis->bFlag = 0;
    if (pThis->pfnDone)
        pThis->pfnDone(pThis->pContext, pThis->pDevice, pThis->pUser);
}
