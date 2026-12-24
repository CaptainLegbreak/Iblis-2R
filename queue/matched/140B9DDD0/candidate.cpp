// Pops the front value of a lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node): copies
// the value out, swings the head, destroys the value left in the old dummy and returns that node to the free list.
// Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Record_140B97A90;
void sub_0000000140B97A90(Record_140B97A90* pRecord);   // 0x0000000140B97A90
void sub_0000000140B9F5C0(Record_140B97A90* pOut, Record_140B97A90* pValue);   // 0x0000000140B9F5C0

struct Node_140B9DDD0;

struct Tagged_140B9DDD0
{
    Node_140B9DDD0* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140B9DDD0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140B9DDD0 Load_140B9DDD0(Tagged_140B9DDD0* p)
{
    Tagged_140B9DDD0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140B9DDD0
{
    Tagged_140B9DDD0 tNext;                 // 0x00
    char aValue[0xC0];                      // 0x10
    Record_140B97A90* Value() { return (Record_140B97A90*)aValue; }
};

struct Node_140B915F0;
struct Head_140B915F0;
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0

struct Queue_140B9DDD0
{
    alignas(16) Tagged_140B9DDD0 tTail;     // 0x00
    alignas(16) Tagged_140B9DDD0 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000140B9DDD0(Record_140B97A90* pOut);
};

// 0x0000000140B9DDD0
bool Queue_140B9DDD0::sub_0000000140B9DDD0(Record_140B97A90* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_140B9DDD0 tHead = Load_140B9DDD0(&this->tHead);
        alignas(16) Tagged_140B9DDD0 tTail = Load_140B9DDD0(&this->tTail);
        Tagged_140B9DDD0 tNext = Load_140B9DDD0(&tHead.pNode->tNext);
        if (tHead == Load_140B9DDD0(&this->tHead))
        {
            if (tHead.pNode == tTail.pNode)
            {
                if (!tNext.pNode)
                    return false;
                _InterlockedCompareExchange128((long long volatile*)&this->tTail, tTail.nTag + 1, (long long)tNext.pNode, (long long*)&tTail);
            }
            else
            {
                sub_0000000140B9F5C0(pOut, tNext.pNode->Value());
                if (_InterlockedCompareExchange128((long long volatile*)&this->tHead, tHead.nTag + 1, (long long)tNext.pNode, (long long*)&tHead))
                {
                    Node_140B9DDD0* pOld = tHead.pNode;
                    sub_0000000140B97A90(pOld->Value());
                    if (pOld)
                        sub_0000000140B915F0((Head_140B915F0*)tFree, (Node_140B915F0*)pOld);
                    return true;
                }
            }
        }
    }
}
