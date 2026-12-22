// Pops the front value of a lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node): copies
// the value out, swings the head, destroys the value left in the old dummy and returns that node to the free list.
// Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Record_140C12750;
void sub_0000000140C12750(Record_140C12750* pRecord);   // 0x0000000140C12750
void sub_0000000140C1A290(Record_140C12750* pOut, Record_140C12750* pValue);   // 0x0000000140C1A290

struct Node_140C18AA0;

struct Tagged_140C18AA0
{
    Node_140C18AA0* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140C18AA0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140C18AA0 Load_140C18AA0(Tagged_140C18AA0* p)
{
    Tagged_140C18AA0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140C18AA0
{
    Tagged_140C18AA0 tNext;                 // 0x00
    char aValue[0xC0];                      // 0x10
    Record_140C12750* Value() { return (Record_140C12750*)aValue; }
};

struct Node_140C0C2C0;
struct Head_140C0C2C0;
void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0

struct Queue_140C18AA0
{
    alignas(16) Tagged_140C18AA0 tTail;     // 0x00
    alignas(16) Tagged_140C18AA0 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000140C18AA0(Record_140C12750* pOut);
};

// 0x0000000140C18AA0
bool Queue_140C18AA0::sub_0000000140C18AA0(Record_140C12750* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_140C18AA0 tHead = Load_140C18AA0(&this->tHead);
        alignas(16) Tagged_140C18AA0 tTail = Load_140C18AA0(&this->tTail);
        Tagged_140C18AA0 tNext = Load_140C18AA0(&tHead.pNode->tNext);
        if (tHead == Load_140C18AA0(&this->tHead))
        {
            if (tHead.pNode == tTail.pNode)
            {
                if (!tNext.pNode)
                    return false;
                _InterlockedCompareExchange128((long long volatile*)&this->tTail, tTail.nTag + 1, (long long)tNext.pNode, (long long*)&tTail);
            }
            else
            {
                sub_0000000140C1A290(pOut, tNext.pNode->Value());
                if (_InterlockedCompareExchange128((long long volatile*)&this->tHead, tHead.nTag + 1, (long long)tNext.pNode, (long long*)&tHead))
                {
                    Node_140C18AA0* pOld = tHead.pNode;
                    sub_0000000140C12750(pOld->Value());
                    if (pOld)
                        sub_0000000140C0C2C0((Head_140C0C2C0*)tFree, (Node_140C0C2C0*)pOld);
                    return true;
                }
            }
        }
    }
}
