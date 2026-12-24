extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Node_1412BFAC0;
struct Tagged_1412BFAC0
{
    Node_1412BFAC0* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_1412BFAC0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_1412BFAC0 Load(Tagged_1412BFAC0* p)
{
    Tagged_1412BFAC0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_1412BFAC0* p, Node_1412BFAC0* pNode, long long nTag, Tagged_1412BFAC0& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_1412BFAC0* p, Node_1412BFAC0* pNode, long long nTag)
{
    Tagged_1412BFAC0 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_1412BFAC0
{
    Tagged_1412BFAC0 tNext;                       // 0x00
    char aValue[0x10];                      // 0x10

    unsigned long long* Value() { return (unsigned long long*)aValue; }
};
struct Pool_140B9FB20;
void* sub_0000000140B912B0(Pool_140B9FB20* pPool);   // 0x0000000140B912B0

struct Queue_1412BFAC0
{
    alignas(16) Tagged_1412BFAC0 tTail;           // 0x00
    alignas(16) Tagged_1412BFAC0 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    Node_1412BFAC0* NewNode(const unsigned long long& tValue)
    {
        Node_1412BFAC0* pNode;
        do
        {
            pNode = (Node_1412BFAC0*)sub_0000000140B912B0((Pool_140B9FB20*)aPool);
        } while (!pNode);
        *pNode->Value() = tValue;
        return pNode;
    }
    void Link(Node_1412BFAC0* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_1412BFAC0 tTail = Load(&this->tTail);
            alignas(16) Tagged_1412BFAC0 tOldTail = tTail;
            alignas(16) Tagged_1412BFAC0 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_1412BFAC0 tOldNext = tNext;
            if (tTail == Load(&this->tTail))
            {
                if (!tNext.pNode)
                {
                    if (CompareExchange(&tTail.pNode->tNext, pNode, tNext.nTag + 1, tOldNext))
                    {
                        CompareExchange(&this->tTail, pNode, tTail.nTag + 1, tOldTail);
                        return;
                    }
                }
                else
                {
                    CompareExchange(&this->tTail, tNext.pNode, tTail.nTag + 1, tOldTail);
                }
            }
        }
    }
    void Push(const unsigned long long& tValue);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node).
// 0x00000001412BFAC0
void Queue_1412BFAC0::Push(const unsigned long long& tValue)
{
    Link(NewNode(tValue));
}
