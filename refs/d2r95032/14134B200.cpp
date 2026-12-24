// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_140C0C2C0
{
// 0x0000000140C0C2C0  pushes a node on a lock-free stack whose head is a {top, tag} pair swapped with one 16-byte
// compare-exchange: reads the head atomically, links the node to the top and retries until it swaps in
// {node, tag + 1}.

extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Node_140C0C2C0
{
    Node_140C0C2C0* pNext;   // 0x00
};

struct __declspec(align(16)) Head_140C0C2C0
{
    Node_140C0C2C0* pTop;   // 0x00
    long long nTag;   // 0x08
};

inline Head_140C0C2C0 Load_140C0C2C0(Head_140C0C2C0* pHead)
{
    Head_140C0C2C0 tHead = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tHead.pTop);
    return tHead;
}

// 0x0000000140C0C2C0
static __declspec(noinline) void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode)
{
    Head_140C0C2C0 tOld = Load_140C0C2C0(pHead);
    do
    {
        pNode->pNext = tOld.pTop;
    } while (!_InterlockedCompareExchange128((long long volatile*)pHead, tOld.nTag + 1, (long long)pNode, (long long*)&tOld.pTop));
}
}

namespace Known_141346940
{

extern "C" unsigned char _InterlockedCompareExchange128(long long volatile*,long long,long long,long long*);
#pragma intrinsic(_InterlockedCompareExchange128)
struct Node_140C0C2C0{Node_140C0C2C0*pNext;};
struct __declspec(align(16)) Head_140C0C2C0{Node_140C0C2C0*pTop;long long nTag;};
// Actual verified C0C2C0 atomic snapshot body; compound memory is accessed only through the documented16-byte intrinsic, not by mis-typed C++ field reads.
static inline Head_140C0C2C0 Load_1346940(Head_140C0C2C0*p){Head_140C0C2C0 value={};_InterlockedCompareExchange128((long long volatile*)p,0,0,(long long*)&value.pTop);return value;}
struct Snapshot_1346940{Node_140C0C2C0*pTop;long long nTag;};
static inline Snapshot_1346940 LoadPlain_1346940(Head_140C0C2C0*p){Snapshot_1346940 value={};_InterlockedCompareExchange128((long long volatile*)p,0,0,(long long*)&value.pTop);return value;}
struct __declspec(align(16)) QueueNode_1346940:Node_140C0C2C0{long long nextTag;unsigned long long value;};
struct Queue_1346940{Head_140C0C2C0 tail,head;char unknown20[0x10];Head_140C0C2C0 freeHead;};
static inline long long NextTag_1346940(long long tag){return static_cast<long long>(static_cast<unsigned long long>(tag)+1);}
// non-original physical stamped queue/payload view. The actual node prefix is aligned for cmpxchg16b, payload is the observed8-byte value at10. Unknown queue interval20..2f is neither initialized nor used.
// 0x0000000141346940
static __declspec(noinline) bool sub_0000000141346940(Queue_1346940*self,unsigned long long*out){for(;;){auto head=Load_1346940(&self->head);auto expectedHead=head;auto tail=Load_1346940(&self->tail);auto expectedTail=tail;auto next=LoadPlain_1346940(reinterpret_cast<Head_140C0C2C0*>(head.pTop));auto check=LoadPlain_1346940(&self->head);if(head.nTag!=check.nTag || head.pTop!=check.pTop)continue;if(head.pTop==tail.pTop){if(!next.pTop)return false;_InterlockedCompareExchange128((long long volatile*)&self->tail,NextTag_1346940(tail.nTag),(long long)next.pTop,(long long*)&expectedTail.pTop);continue;}*out=static_cast<QueueNode_1346940*>(next.pTop)->value;if(_InterlockedCompareExchange128((long long volatile*)&self->head,NextTag_1346940(head.nTag),(long long)next.pTop,(long long*)&expectedHead.pTop)){if(expectedHead.pTop)Known_140C0C2C0::sub_0000000140C0C2C0((Known_140C0C2C0::Head_140C0C2C0*)&self->freeHead, (Known_140C0C2C0::Node_140C0C2C0*)expectedHead.pTop);return true;}}}
}

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_140C0C2C0 { Node_140C0C2C0* pNext; };
struct __declspec(align(16)) Head_140C0C2C0 { Node_140C0C2C0* pTop; long long nTag; };
struct Queue_1346940 { Head_140C0C2C0 tail, head; char unknown20[0x10]; Head_140C0C2C0 freeHead; };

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
        if (!Known_141346940::sub_0000000141346940((Known_141346940::Queue_1346940*)&pWorker->tQueue, (unsigned long long*)&nValue))
            break;
    }
    sub_0000000141345930(pWorker, -1, pOwner->pContext);
}
