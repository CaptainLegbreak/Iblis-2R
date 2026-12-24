#include <new>

extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Settings_140B9F760
{
    char aData[0xF0];

    Settings_140B9F760() { sub_0000000140BB39A0(); }
    void sub_0000000140BB39A0();            // 0x0000000140BB39A0
    Settings_140B9F760& operator=(const Settings_140B9F760& tOther);   // 0x0000000140B9F760
};

struct Node_140B9E170;
struct Tagged_140B9E170
{
    Node_140B9E170* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_140B9E170& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_140B9E170 Load(Tagged_140B9E170* p)
{
    Tagged_140B9E170 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_140B9E170* p, Node_140B9E170* pNode, long long nTag, Tagged_140B9E170& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_140B9E170* p, Node_140B9E170* pNode, long long nTag)
{
    Tagged_140B9E170 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_140B9E170
{
    Tagged_140B9E170 tNext;                       // 0x00
    char aValue[0xF0];                      // 0x10

    Settings_140B9F760* Value() { return (Settings_140B9F760*)aValue; }
};
struct Pool_140B9FB20;
void* sub_0000000140B912B0(Pool_140B9FB20* pPool);   // 0x0000000140B912B0

struct Queue_140B9E170
{
    alignas(16) Tagged_140B9E170 tTail;           // 0x00
    alignas(16) Tagged_140B9E170 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    Node_140B9E170* NewNode(const Settings_140B9F760& tValue)
    {
        Node_140B9E170* pNode;
        do
        {
            pNode = (Node_140B9E170*)sub_0000000140B912B0((Pool_140B9FB20*)aPool);
        } while (!pNode);
        new (pNode->Value()) Settings_140B9F760;
        *pNode->Value() = tValue;
        return pNode;
    }
    void Link(Node_140B9E170* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_140B9E170 tTail = Load(&this->tTail);
            alignas(16) Tagged_140B9E170 tOldTail = tTail;
            alignas(16) Tagged_140B9E170 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_140B9E170 tOldNext = tNext;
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
    void Push(const Settings_140B9F760& tValue);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node).
// 0x0000000140B9E170
void Queue_140B9E170::Push(const Settings_140B9F760& tValue)
{
    Link(NewNode(tValue));
}
