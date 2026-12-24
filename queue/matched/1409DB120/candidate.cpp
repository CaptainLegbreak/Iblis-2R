// 0x00000001409DB120  submits a request: when the system queues work it marks the request pending (1) and posts a type-2 command for it, otherwise it handles the request at once under the system lock

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Batch_00000001409DDE60
{
    char unk0x00[0x10];
    int nState;                             // 0x10
};
struct Payload_1409D3A10
{
    Batch_00000001409DDE60* pRequest;            // 0x00
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
    unsigned long long n38;                 // 0x38
    unsigned long long n40;                 // 0x40
    unsigned long long n48;                 // 0x48
    unsigned long long n50;                 // 0x50
};
struct Queue_1409D3A10
{
    char unk0x000[0x30];
    _RTL_SRWLOCK tLock;                     // 0x30
    char unk0x038[0x4D8 - 0x38];
    bool bQueued;                           // 0x4D8
};
struct Context_00000001409DDE60
{
    void Flush(Batch_00000001409DDE60* pBatch);   // 0x00000001409DDE60
    char unk0x00[0x38];
    int nId;                                // 0x38
    char unk0x3C[0x40 - 0x3C];
    Queue_1409D3A10* pSystem;              // 0x40
};

void sub_00000001409D3A10(Queue_1409D3A10* pQueue, unsigned char nType, int nValue, void* pContext, const Payload_1409D3A10& tPayload);   // 0x00000001409D3A10

// 0x00000001409DB120
void sub_00000001409DB120(Context_00000001409DDE60* pClient, Batch_00000001409DDE60* pRequest)
{
    Queue_1409D3A10* pSystem = pClient->pSystem;
    if (pSystem->bQueued)
    {
        int nId = pClient->nId;
        Payload_1409D3A10 tCommand = { pRequest };
        pRequest->nState = 1;
        sub_00000001409D3A10(pSystem, 2, nId, (void*)pClient, *(const Payload_1409D3A10*)(&tCommand));
    }
    else
    {
        AcquireSRWLockExclusive(&pSystem->tLock);
        pClient->Flush(pRequest);
        ReleaseSRWLockExclusive(&pSystem->tLock);
    }
}
