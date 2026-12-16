// 0x0000000140A4DE10  submits a request: when the system queues work it marks the request pending (1) and posts a type-2 command for it, otherwise it handles the request at once under the system lock

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Request_140A4DE10
{
    char unk0x00[0x10];
    int nState;                             // 0x10
};
struct Command_140A4DE10
{
    Request_140A4DE10* pRequest;            // 0x00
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
struct System_140A4DE10
{
    char unk0x000[0x30];
    _RTL_SRWLOCK tLock;                     // 0x30
    char unk0x038[0x4D8 - 0x38];
    bool bQueued;                           // 0x4D8
};
struct Client_140A4DE10
{
    char unk0x00[0x38];
    int nId;                                // 0x38
    char unk0x3C[0x40 - 0x3C];
    System_140A4DE10* pSystem;              // 0x40
};

void sub_0000000140A46700(System_140A4DE10* pSystem, unsigned char nType, int nId, Client_140A4DE10* pClient, Command_140A4DE10* pCommand);   // 0x0000000140A46700
void sub_0000000140A50B50(Client_140A4DE10* pClient, Request_140A4DE10* pRequest);   // 0x0000000140A50B50

// 0x0000000140A4DE10
void sub_0000000140A4DE10(Client_140A4DE10* pClient, Request_140A4DE10* pRequest)
{
    System_140A4DE10* pSystem = pClient->pSystem;
    if (pSystem->bQueued)
    {
        int nId = pClient->nId;
        Command_140A4DE10 tCommand = { pRequest };
        pRequest->nState = 1;
        sub_0000000140A46700(pSystem, 2, nId, pClient, &tCommand);
    }
    else
    {
        AcquireSRWLockExclusive(&pSystem->tLock);
        sub_0000000140A50B50(pClient, pRequest);
        ReleaseSRWLockExclusive(&pSystem->tLock);
    }
}
