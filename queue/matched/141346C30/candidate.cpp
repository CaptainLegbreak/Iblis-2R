#include <new>

extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

// A counted reference.
struct Handle_14090FB40
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    Handle_14090FB40() : pObject(nullptr), pControl(nullptr) {}
    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001413492F0
};

struct Node_141346C30;
struct Tagged_141346C30
{
    Node_141346C30* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_141346C30& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_141346C30 Load(Tagged_141346C30* p)
{
    Tagged_141346C30 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_141346C30* p, Node_141346C30* pNode, long long nTag, Tagged_141346C30& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_141346C30* p, Node_141346C30* pNode, long long nTag)
{
    Tagged_141346C30 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_141346C30
{
    Tagged_141346C30 tNext;                       // 0x00
    char aValue[0x10];                      // 0x10

    Handle_14090FB40* Value() { return (Handle_14090FB40*)aValue; }
};
struct Pool_140C1A7F0;
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool);   // 0x0000000140C0BF80

struct Queue_141346C30
{
    alignas(16) Tagged_141346C30 tTail;           // 0x00
    alignas(16) Tagged_141346C30 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    Node_141346C30* NewNode(const Handle_14090FB40& tValue)
    {
        Node_141346C30* pNode;
        do
        {
            pNode = (Node_141346C30*)sub_0000000140C0BF80((Pool_140C1A7F0*)aPool);
        } while (!pNode);
        new (pNode->Value()) Handle_14090FB40;
        *pNode->Value() = tValue;
        return pNode;
    }
    void Link(Node_141346C30* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_141346C30 tTail = Load(&this->tTail);
            alignas(16) Tagged_141346C30 tOldTail = tTail;
            alignas(16) Tagged_141346C30 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_141346C30 tOldNext = tNext;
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
    void Push(const Handle_14090FB40& tValue);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node).
// 0x0000000141346C30
void Queue_141346C30::Push(const Handle_14090FB40& tValue)
{
    Link(NewNode(tValue));
}
