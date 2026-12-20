#include <cstring>

struct Handle_140E36250;
struct State_140E36250
{
    void* pMessage;                                                  // 0x00
};

// The descriptor a handle is opened against: type 5 with bit 0 of its flags set; +0x10 opens, +0x18 closes.
struct Desc_140E36250
{
    void* pContext;                                                  // 0x00
    int nType;                                                       // 0x08
    unsigned int nFlags;                                             // 0x0C
    int (*pfOpen)(Handle_140E36250* pHandle, int nMode);             // 0x10
    void (*pfClose)(State_140E36250* pState);                        // 0x18
};

struct Handle_140E36250
{
    void* pContext;                                                  // 0x00
    Desc_140E36250* pDesc;                                           // 0x08
    long long nStatus;                                               // 0x10
    void* pMessage;                                                  // 0x18
    void* p20;                                                       // 0x20
    void* p28;                                                       // 0x28
    State_140E36250* pState;                                         // 0x30
};

// Opens pHandle on pDesc: 8 without both, 3 for another type, 4 without the flag, else what the descriptor's open
// returns (on failure the message is kept and the state closed). The result is also left in the handle.
// 0x0000000140E36250
int sub_0000000140E36250(Handle_140E36250* pHandle, Desc_140E36250* pDesc)
{
    int nResult;
    if (!pHandle || !pDesc)
        nResult = 8;
    else if (pDesc->nType != 5)
        nResult = 3;
    else if (!(pDesc->nFlags & 1))
        nResult = 4;
    else
    {
        memset(pHandle, 0, sizeof(*pHandle));
        pHandle->pDesc = pDesc;
        pHandle->pContext = pDesc->pContext;
        nResult = pDesc->pfOpen(pHandle, 0);
        if (nResult)
        {
            pHandle->pMessage = pHandle->pState ? pHandle->pState->pMessage : nullptr;
            if (pHandle->pDesc && pHandle->pState)
            {
                pHandle->pDesc->pfClose(pHandle->pState);
                pHandle->pDesc = nullptr;
                pHandle->pContext = nullptr;
                pHandle->pState = nullptr;
            }
        }
    }
    if (pHandle)
        *(int*)&pHandle->nStatus = nResult;
    return nResult;
}
