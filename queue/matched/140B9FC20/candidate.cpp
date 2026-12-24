extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Text_140B9FC20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x10];                     // 0x18

};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Entry_140B9FC20
{
    int nKind;                              // 0x00
    char aUnknown04[4];
    int nValue;                             // 0x08
    char aUnknown0C[4];
    Text_140B9FC20 tText;                         // 0x10

    Entry_140B9FC20& operator=(const Entry_140B9FC20& tOther)
    {
        nKind = tOther.nKind;
        nValue = tOther.nValue;
        ((String_1400357E0*)(&tText))->assign(tOther.tText.pData, tOther.tText.nSize);
        return *this;
    }
};

struct Node_140B9FC20;
struct Tagged_140B9FC20
{
    Node_140B9FC20* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140B9FC20& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140B9FC20 Load(Tagged_140B9FC20* p)
{
    Tagged_140B9FC20 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_140B9FC20* p, Node_140B9FC20* pNode, long long nTag, Tagged_140B9FC20& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_140B9FC20* p, Node_140B9FC20* pNode, long long nTag)
{
    Tagged_140B9FC20 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_140B9FC20
{
    Tagged_140B9FC20 tNext;                       // 0x00
    char aValue[0x40];                      // 0x10

    Entry_140B9FC20* Value() { return (Entry_140B9FC20*)aValue; }
};
struct Pool_140B9FB20;
void* sub_0000000140B912B0(Pool_140B9FB20* pPool);   // 0x0000000140B912B0

struct Queue_140B9FC20
{
    alignas(16) Tagged_140B9FC20 tTail;           // 0x00
    alignas(16) Tagged_140B9FC20 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    void Link(Node_140B9FC20* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_140B9FC20 tTail = Load(&this->tTail);
            alignas(16) Tagged_140B9FC20 tOldTail = tTail;
            alignas(16) Tagged_140B9FC20 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_140B9FC20 tOldNext = tNext;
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
    bool Push(const Entry_140B9FC20& tValue);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node). Returns false
// when there is no memory.
// 0x0000000140B9FC20
bool Queue_140B9FC20::Push(const Entry_140B9FC20& tValue)
{
    Node_140B9FC20* const pNode = (Node_140B9FC20*)sub_0000000140B912B0((Pool_140B9FB20*)aPool);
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
