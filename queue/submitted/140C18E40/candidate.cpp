#include <new>

extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Settings_140C1A430
{
    char aData[0xF0];

    Settings_140C1A430() { sub_0000000140C2E8F0(); }
    void sub_0000000140C2E8F0();            // 0x0000000140C2E8F0
    Settings_140C1A430& operator=(const Settings_140C1A430& tOther);   // 0x0000000140C1A430
};

struct Node_140C18E40;
struct Tagged_140C18E40
{
    Node_140C18E40* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140C18E40& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140C18E40 Load(Tagged_140C18E40* p)
{
    Tagged_140C18E40 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_140C18E40* p, Node_140C18E40* pNode, long long nTag, Tagged_140C18E40& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_140C18E40* p, Node_140C18E40* pNode, long long nTag)
{
    Tagged_140C18E40 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_140C18E40
{
    Tagged_140C18E40 tNext;                       // 0x00
    char aValue[0xF0];                      // 0x10

    Settings_140C1A430* Value() { return (Settings_140C1A430*)aValue; }
};
struct Pool_140C1A7F0;
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool);   // 0x0000000140C0BF80

struct Queue_140C18E40
{
    alignas(16) Tagged_140C18E40 tTail;           // 0x00
    alignas(16) Tagged_140C18E40 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    Node_140C18E40* NewNode(const Settings_140C1A430& tValue)
    {
        Node_140C18E40* pNode;
        do
        {
            pNode = (Node_140C18E40*)sub_0000000140C0BF80((Pool_140C1A7F0*)aPool);
        } while (!pNode);
        new (pNode->Value()) Settings_140C1A430;
        *pNode->Value() = tValue;
        return pNode;
    }
    void Link(Node_140C18E40* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_140C18E40 tTail = Load(&this->tTail);
            alignas(16) Tagged_140C18E40 tOldTail = tTail;
            alignas(16) Tagged_140C18E40 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_140C18E40 tOldNext = tNext;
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
    void Push(const Settings_140C1A430& tValue);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node).
// 0x0000000140C18E40
void Queue_140C18E40::Push(const Settings_140C1A430& tValue)
{
    Link(NewNode(tValue));
}
