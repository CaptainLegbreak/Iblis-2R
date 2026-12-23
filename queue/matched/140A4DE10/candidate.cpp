// 0x0000000140A4DE10  submits a request: when the system queues work it marks the request pending (1) and posts a type-2 command for it, otherwise it handles the request at once under the system lock

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Batch_0000000140A50B50
{
    char unk0x00[0x10];
    int nState;                             // 0x10
};
struct Payload_140A46700
{
    Batch_0000000140A50B50* pRequest;            // 0x00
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
struct Queue_140A46700
{
    char unk0x000[0x30];
    _RTL_SRWLOCK tLock;                     // 0x30
    char unk0x038[0x4D8 - 0x38];
    bool bQueued;                           // 0x4D8
};
struct Context_0000000140A50B50
{
    void Flush(Batch_0000000140A50B50* pBatch);   // 0x0000000140A50B50
    char unk0x00[0x38];
    int nId;                                // 0x38
    char unk0x3C[0x40 - 0x3C];
    Queue_140A46700* pSystem;              // 0x40
};

void sub_0000000140A46700(Queue_140A46700* pQueue, unsigned char nType, int nValue, void* pContext, const Payload_140A46700& tPayload);   // 0x0000000140A46700

// 0x0000000140A4DE10
void sub_0000000140A4DE10(Context_0000000140A50B50* pClient, Batch_0000000140A50B50* pRequest)
{
    Queue_140A46700* pSystem = pClient->pSystem;
    if (pSystem->bQueued)
    {
        int nId = pClient->nId;
        Payload_140A46700 tCommand = { pRequest };
        pRequest->nState = 1;
        sub_0000000140A46700(pSystem, 2, nId, (void*)pClient, *(const Payload_140A46700*)(&tCommand));
    }
    else
    {
        AcquireSRWLockExclusive(&pSystem->tLock);
        pClient->Flush(pRequest);
        ReleaseSRWLockExclusive(&pSystem->tLock);
    }
}
