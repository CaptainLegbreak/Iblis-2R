// Pops the front value of a lock-free FIFO (Michael-Scott queue with tagged head and tail and a dummy node): copies
// the value out, swings the head, destroys the value left in the old dummy and returns that node to the free list.
// Returns false when the queue is empty.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Object_140B89DF0;
void sub_0000000140B89DF0(Object_140B89DF0* pThis);   // 0x0000000140B89DF0
void sub_0000000140B9F760(Object_140B89DF0* pOut, Object_140B89DF0* pValue);   // 0x0000000140B9F760

struct Node_140B9E320;

struct Tagged_140B9E320
{
    Node_140B9E320* pNode;                  // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140B9E320& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140B9E320 Load_140B9E320(Tagged_140B9E320* p)
{
    Tagged_140B9E320 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}

struct alignas(16) Node_140B9E320
{
    Tagged_140B9E320 tNext;                 // 0x00
    char aValue[0xC0];                      // 0x10
    Object_140B89DF0* Value() { return (Object_140B89DF0*)aValue; }
};

struct Node_140B915F0;
struct Head_140B915F0;
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0

struct Queue_140B9E320
{
    alignas(16) Tagged_140B9E320 tTail;     // 0x00
    alignas(16) Tagged_140B9E320 tHead;     // 0x10
    char unk0x20[0x10];
    char tFree[0x10];                       // 0x30

    bool sub_0000000140B9E320(Object_140B89DF0* pOut);
};

// 0x0000000140B9E320
bool Queue_140B9E320::sub_0000000140B9E320(Object_140B89DF0* pOut)
{
    for (;;)
    {
        alignas(16) Tagged_140B9E320 tHead = Load_140B9E320(&this->tHead);
        alignas(16) Tagged_140B9E320 tTail = Load_140B9E320(&this->tTail);
        Tagged_140B9E320 tNext = Load_140B9E320(&tHead.pNode->tNext);
        if (tHead == Load_140B9E320(&this->tHead))
        {
            if (tHead.pNode == tTail.pNode)
            {
                if (!tNext.pNode)
                    return false;
                _InterlockedCompareExchange128((long long volatile*)&this->tTail, tTail.nTag + 1, (long long)tNext.pNode, (long long*)&tTail);
            }
            else
            {
                sub_0000000140B9F760(pOut, tNext.pNode->Value());
                if (_InterlockedCompareExchange128((long long volatile*)&this->tHead, tHead.nTag + 1, (long long)tNext.pNode, (long long*)&tHead))
                {
                    Node_140B9E320* pOld = tHead.pNode;
                    sub_0000000140B89DF0(pOld->Value());
                    if (pOld)
                        sub_0000000140B915F0((Head_140B915F0*)tFree, (Node_140B915F0*)pOld);
                    return true;
                }
            }
        }
    }
}
