// Submits the recorded command lists, if any, noting the failure and its call name, then clears the list.
struct Queue_0000000140A360E0;

int sub_0000000140A1F3D0(char* pQueue, void* pCommandQueue, void* pLists, void* pFence, unsigned int nCount);   // 0x0000000140A1F3D0

struct Submitter_0000000140A360E0
{
    char unk0x00[0x20];
    char* pDevice;   // 0x20
    char unk0x28[0x08];
    void* pCommandQueue;   // 0x30
    char unk0x38[0x20];
    void* pLists;   // 0x58
    unsigned long long nCount;   // 0x60
    char unk0x68[0x08];
    void* pFence;   // 0x70
    unsigned long long nPending;   // 0x78
    char unk0x80[0x28];
    int nError;   // 0xA8
    char unk0xAC[0x04];
    const char* szFailedCall;   // 0xB0
};

// 0x0000000140A360E0
void sub_0000000140A360E0(Submitter_0000000140A360E0* pThis)
{
    unsigned int nCount = (unsigned int)pThis->nCount;
    if (!nCount)
    {
        return;
    }
    int nResult = sub_0000000140A1F3D0(pThis->pDevice + 0x2D0, pThis->pCommandQueue, pThis->pLists, pThis->pFence, nCount);
    if (nResult < 0)
    {
        pThis->nError = nResult;
        pThis->szFailedCall = "ExecuteCommandLists";
    }
    pThis->nCount = 0;
    pThis->nPending = 0;
}
