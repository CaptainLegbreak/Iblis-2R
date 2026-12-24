struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Request_1409DB120
{
    char unk0x00[0x10];
    int nState;                             // 0x10
};
struct Command_1409DB120
{
    Request_1409DB120* pRequest;            // 0x00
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
struct System_1409DB120
{
    char unk0x000[0x30];
    _RTL_SRWLOCK tLock;                     // 0x30
    char unk0x038[0x4D8 - 0x38];
    bool bQueued;                           // 0x4D8
    bool bStopped;                          // 0x4D9
};
struct Client_1409DB120;

// The outcome of a synchronous request.
struct Result_1409DB280
{
    bool bFailed;                           // 0x00
    bool b01;                               // 0x01
    int n04;                                // 0x04
};

struct Client_1409DB280
{
    char unk0x00[0x38];
    int nId;                                // 0x38
    char unk0x3C[0x40 - 0x3C];
    System_1409DB120* pSystem;              // 0x40
    char unk0x48[0x8];
    Request_1409DB120 tRequest;             // 0x50

    Result_1409DB280 sub_00000001409DB280();
};

void sub_00000001409D3A10(System_1409DB120* pSystem, unsigned char nType, int nId, Client_1409DB120* pClient, Command_1409DB120* pCommand);   // 0x00000001409D3A10
// iblis: differs the same function, seen through the types this unit names (queue, client and command payload)
struct Batch_00000001409DDE60;
struct Context_00000001409DDE60
{
    void Flush(Batch_00000001409DDE60* pBatch);   // 0x00000001409DDE60
};
struct Owner_1409D11F0;
void sub_00000001409D11F0(Owner_1409D11F0* pThis);   // 0x00000001409D11F0
bool sub_00000001409D0950(System_1409DB120* pSystem, Request_1409DB120* pRequest, long long nTimeout);   // 0x00000001409D0950
extern const long long g_000000014158EF70;   // 0x000000014158EF70

// Runs the client's own request and waits for it with no time limit: posted to the queue as a type-2 command when the
// system queues work (nothing at all once it has stopped), else handled at once under the system lock.
// 0x00000001409DB280
Result_1409DB280 Client_1409DB280::sub_00000001409DB280()
{
    System_1409DB120* pSystem = this->pSystem;
    if (pSystem->bQueued)
    {
        if (pSystem->bStopped)
        {
            Result_1409DB280 tResult;
            tResult.bFailed = false;
            tResult.b01 = false;
            tResult.n04 = 0;
            return tResult;
        }
        int nId = this->nId;
        Request_1409DB120* pRequest = &tRequest;
        pRequest->nState = 1;
        Command_1409DB120 tCommand = { pRequest };
        sub_00000001409D3A10(pSystem, 2, nId, (Client_1409DB120*)this, &tCommand);
    }
    else
    {
        AcquireSRWLockExclusive(&pSystem->tLock);
        sub_00000001409D11F0((Owner_1409D11F0*)this->pSystem);
        ((Context_00000001409DDE60*)this)->Flush((Batch_00000001409DDE60*)&tRequest);
        ReleaseSRWLockExclusive(&pSystem->tLock);
    }
    if (!sub_00000001409D0950(this->pSystem, &tRequest, g_000000014158EF70))
    {
        Result_1409DB280 tResult;
        tResult.bFailed = true;
        tResult.b01 = false;
        tResult.n04 = 0;
        return tResult;
    }
    Result_1409DB280 tResult;
    tResult.bFailed = false;
    tResult.b01 = false;
    tResult.n04 = 0;
    return tResult;
}
