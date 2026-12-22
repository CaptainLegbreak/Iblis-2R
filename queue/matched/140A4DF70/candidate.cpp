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
    bool bStopped;                          // 0x4D9
};
struct Client_140A4DE10;

// The outcome of a synchronous request.
struct Result_140A4DF70
{
    bool bFailed;                           // 0x00
    bool b01;                               // 0x01
    int n04;                                // 0x04
};

struct Client_140A4DF70
{
    char unk0x00[0x38];
    int nId;                                // 0x38
    char unk0x3C[0x40 - 0x3C];
    System_140A4DE10* pSystem;              // 0x40
    char unk0x48[0x8];
    Request_140A4DE10 tRequest;             // 0x50

    Result_140A4DF70 sub_0000000140A4DF70();
};

void sub_0000000140A46700(System_140A4DE10* pSystem, unsigned char nType, int nId, Client_140A4DE10* pClient, Command_140A4DE10* pCommand);   // 0x0000000140A46700
// iblis: differs the same function, seen through the types this unit names (queue, client and command payload)
struct Batch_0000000140A50B50;
struct Context_0000000140A50B50
{
    void Flush(Batch_0000000140A50B50* pBatch);   // 0x0000000140A50B50
};
struct Owner_140A43EE0;
void sub_0000000140A43EE0(Owner_140A43EE0* pThis);   // 0x0000000140A43EE0
bool sub_0000000140A43640(System_140A4DE10* pSystem, Request_140A4DE10* pRequest, long long nTimeout);   // 0x0000000140A43640
extern const long long g_0000000141670D20;   // 0x0000000141670D20

// Runs the client's own request and waits for it with no time limit: posted to the queue as a type-2 command when the
// system queues work (nothing at all once it has stopped), else handled at once under the system lock.
// 0x0000000140A4DF70
Result_140A4DF70 Client_140A4DF70::sub_0000000140A4DF70()
{
    System_140A4DE10* pSystem = this->pSystem;
    if (pSystem->bQueued)
    {
        if (pSystem->bStopped)
        {
            Result_140A4DF70 tResult;
            tResult.bFailed = false;
            tResult.b01 = false;
            tResult.n04 = 0;
            return tResult;
        }
        int nId = this->nId;
        Request_140A4DE10* pRequest = &tRequest;
        pRequest->nState = 1;
        Command_140A4DE10 tCommand = { pRequest };
        sub_0000000140A46700(pSystem, 2, nId, (Client_140A4DE10*)this, &tCommand);
    }
    else
    {
        AcquireSRWLockExclusive(&pSystem->tLock);
        sub_0000000140A43EE0((Owner_140A43EE0*)this->pSystem);
        ((Context_0000000140A50B50*)this)->Flush((Batch_0000000140A50B50*)&tRequest);
        ReleaseSRWLockExclusive(&pSystem->tLock);
    }
    if (!sub_0000000140A43640(this->pSystem, &tRequest, g_0000000141670D20))
    {
        Result_140A4DF70 tResult;
        tResult.bFailed = true;
        tResult.b01 = false;
        tResult.n04 = 0;
        return tResult;
    }
    Result_140A4DF70 tResult;
    tResult.bFailed = false;
    tResult.b01 = false;
    tResult.n04 = 0;
    return tResult;
}
