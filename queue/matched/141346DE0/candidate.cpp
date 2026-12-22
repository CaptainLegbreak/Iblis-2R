// Pops the front value of a lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node): copies
// the value out, swings the head and returns the old dummy node to the free list.
// Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Handle_14090FB40
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001413492F0
};

struct Node_141346DE0;

struct Tagged_141346DE0
{
    Node_141346DE0* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_141346DE0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_141346DE0 Load_141346DE0(Tagged_141346DE0* p)
{
    Tagged_141346DE0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_141346DE0
{
    Tagged_141346DE0 tNext;                 // 0x00
    alignas(8) char aValue[0x10];           // 0x10
    Handle_14090FB40* Value() { return (Handle_14090FB40*)aValue; }
};

struct QueueNode_141349E30;
struct Queue_141346BB0;
void sub_000000014134A530(Queue_141346BB0* pHead, QueueNode_141349E30* pNode);   // 0x000000014134A530

struct Queue_141346DE0
{
    alignas(16) Tagged_141346DE0 tTail;     // 0x00
    alignas(16) Tagged_141346DE0 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000141346DE0(Handle_14090FB40* pOut);
};

// 0x0000000141346DE0
bool Queue_141346DE0::sub_0000000141346DE0(Handle_14090FB40* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_141346DE0 tHead = Load_141346DE0(&this->tHead);
        alignas(16) Tagged_141346DE0 tTail = Load_141346DE0(&this->tTail);
        Tagged_141346DE0 tNext = Load_141346DE0(&tHead.pNode->tNext);
        if (tHead == Load_141346DE0(&this->tHead))
        {
            if (tHead.pNode == tTail.pNode)
            {
                if (!tNext.pNode)
                    return false;
                _InterlockedCompareExchange128((long long volatile*)&this->tTail, tTail.nTag + 1, (long long)tNext.pNode, (long long*)&tTail);
            }
            else
            {
                *pOut = *tNext.pNode->Value();
                if (_InterlockedCompareExchange128((long long volatile*)&this->tHead, tHead.nTag + 1, (long long)tNext.pNode, (long long*)&tHead))
                {
                    Node_141346DE0* pOld = tHead.pNode;
                    sub_000000014134A530((Queue_141346BB0*)this, (QueueNode_141349E30*)pOld);
                    return true;
                }
            }
        }
    }
}
