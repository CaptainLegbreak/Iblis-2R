struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_140C0C2C0 { Node_140C0C2C0* pNext; };
struct __declspec(align(16)) Head_140C0C2C0 { Node_140C0C2C0* pTop; long long nTag; };
struct Queue_1346940 { Head_140C0C2C0 tail, head; char unknown20[0x10]; Head_140C0C2C0 freeHead; };

bool sub_0000000141346940(Queue_1346940* self, unsigned long long* out);   // 0x0000000141346940

struct Worker_14134B200
{
    char _unk0x00[0x30];
    Queue_1346940 tQueue;           // 0x30
    char _unk0x70[0x2B1 - 0x70];
    bool bStopped;                  // 0x2B1
    char _unk0x2B2[6];
    _RTL_SRWLOCK tLock;             // 0x2B8
};

void sub_0000000141345930(Worker_14134B200* pWorker, int nIndex, void* pContext);   // 0x0000000141345930

struct Pending_14134B200
{
    char _unk0x00[8];
    volatile int nCount;            // 0x08
};

inline bool IsEmpty_14134B200(Pending_14134B200* pPending)
{
    return pPending ? pPending->nCount == 0 : true;
}

struct Owner_14134B200
{
    void* pVtbl;                    // 0x00
    Worker_14134B200* pWorker;      // 0x08
    void* pContext;                 // 0x10
    char _unk0x18[8];
    Pending_14134B200* pPending;    // 0x20
};

// Unless the worker is stopped, drains its queue and hands it the context.
// 0x000000014134B200
void sub_000000014134B200(Owner_14134B200* pOwner)
{
    if (IsEmpty_14134B200(pOwner->pPending))
        return;

    Worker_14134B200* pWorker = pOwner->pWorker;
    AcquireSRWLockExclusive(&pWorker->tLock);
    bool bStopped = pWorker->bStopped;
    ReleaseSRWLockExclusive(&pWorker->tLock);
    if (bStopped)
        return;

    for (;;)
    {
        unsigned long long nValue;
        if (!sub_0000000141346940(&pWorker->tQueue, &nValue))
            break;
    }
    sub_0000000141345930(pWorker, -1, pOwner->pContext);
}
