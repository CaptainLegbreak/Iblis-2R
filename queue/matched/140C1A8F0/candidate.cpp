extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Text_140C1A8F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

};
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct Entry_140C1A8F0
{
    int nKind;                              // 0x00
    char aUnknown04[4];
    int nValue;                             // 0x08
    char aUnknown0C[4];
    Text_140C1A8F0 tText;                         // 0x10

    Entry_140C1A8F0& operator=(const Entry_140C1A8F0& tOther)
    {
        nKind = tOther.nKind;
        nValue = tOther.nValue;
        ((String_140035890*)(&tText))->assign(tOther.tText.pData, tOther.tText.nSize);
        return *this;
    }
};

struct Node_140C1A8F0;
struct Tagged_140C1A8F0
{
    Node_140C1A8F0* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140C1A8F0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140C1A8F0 Load(Tagged_140C1A8F0* p)
{
    Tagged_140C1A8F0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_140C1A8F0* p, Node_140C1A8F0* pNode, long long nTag, Tagged_140C1A8F0& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_140C1A8F0* p, Node_140C1A8F0* pNode, long long nTag)
{
    Tagged_140C1A8F0 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_140C1A8F0
{
    Tagged_140C1A8F0 tNext;                       // 0x00
    char aValue[0x40];                      // 0x10

    Entry_140C1A8F0* Value() { return (Entry_140C1A8F0*)aValue; }
};
struct Pool_140C1A7F0;
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool);   // 0x0000000140C0BF80

struct Queue_140C1A8F0
{
    alignas(16) Tagged_140C1A8F0 tTail;           // 0x00
    alignas(16) Tagged_140C1A8F0 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    void Link(Node_140C1A8F0* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_140C1A8F0 tTail = Load(&this->tTail);
            alignas(16) Tagged_140C1A8F0 tOldTail = tTail;
            alignas(16) Tagged_140C1A8F0 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_140C1A8F0 tOldNext = tNext;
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
    bool Push(const Entry_140C1A8F0& tValue);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node). Returns false
// when there is no memory.
// 0x0000000140C1A8F0
bool Queue_140C1A8F0::Push(const Entry_140C1A8F0& tValue)
{
    Node_140C1A8F0* const pNode = (Node_140C1A8F0*)sub_0000000140C0BF80((Pool_140C1A7F0*)aPool);
    if (!pNode)
        return false;
    // An empty entry first: its text starts out in the buffer inside it.
    pNode->Value()->nKind = 0;
    pNode->Value()->tText.nSize = 0;
    pNode->Value()->tText.pData = pNode->Value()->tText.aBuffer;
    pNode->Value()->tText.nCapacity = 0x800000000000000F;
    *pNode->Value()->tText.pData = 0;
    *pNode->Value() = tValue;
    Link(pNode);
    return true;
}
