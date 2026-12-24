// Pops the front value of a lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node): copies
// the value out, swings the head and returns the old dummy node to the free list.
// Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x00000001412C2510
};

struct Node_1412C00F0;

struct Tagged_1412C00F0
{
    Node_1412C00F0* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_1412C00F0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_1412C00F0 Load_1412C00F0(Tagged_1412C00F0* p)
{
    Tagged_1412C00F0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_1412C00F0
{
    Tagged_1412C00F0 tNext;                 // 0x00
    alignas(8) char aValue[0x10];           // 0x10
    Handle_14089E520* Value() { return (Handle_14089E520*)aValue; }
};

struct Node_1412C3750;
struct Owner_1412C3750;
void sub_00000001412C3750(Owner_1412C3750* pThis, Node_1412C3750* pNode);   // 0x00000001412C3750

struct Queue_1412C00F0
{
    alignas(16) Tagged_1412C00F0 tTail;     // 0x00
    alignas(16) Tagged_1412C00F0 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_00000001412C00F0(Handle_14089E520* pOut);
};

// 0x00000001412C00F0
bool Queue_1412C00F0::sub_00000001412C00F0(Handle_14089E520* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_1412C00F0 tHead = Load_1412C00F0(&this->tHead);
        alignas(16) Tagged_1412C00F0 tTail = Load_1412C00F0(&this->tTail);
        Tagged_1412C00F0 tNext = Load_1412C00F0(&tHead.pNode->tNext);
        if (tHead == Load_1412C00F0(&this->tHead))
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
                    Node_1412C00F0* pOld = tHead.pNode;
                    sub_00000001412C3750((Owner_1412C3750*)this, (Node_1412C3750*)pOld);
                    return true;
                }
            }
        }
    }
}
