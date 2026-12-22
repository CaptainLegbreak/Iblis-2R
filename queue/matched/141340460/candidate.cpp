#include <new>

extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1401048D0;
void sub_0000000140104C30(Array_1401048D0* pArray, const char* pFirst, const char* pLast);   // 0x0000000140104C30
struct CharVector_140A60160
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    CharVector_140A60160() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    CharVector_140A60160(const char* pFirst, const char* pLast) : CharVector_140A60160()
    {
        sub_0000000140104C30((Array_1401048D0*)this, pFirst, pLast);
    }
    ~CharVector_140A60160()
    {
        if (!bNotOwned)
        {
            IAllocator_415AEB00* const pAllocator = sub_0000000140BB4BD0();
            pAllocator->Free(pData);
        }
    }
};
CharVector_140A60160* sub_0000000140A60160(CharVector_140A60160* pThis, const CharVector_140A60160* pOther);   // 0x0000000140A60160

struct Text_141340460
{
    const char* pData;                      // 0x00
    char aUnknown08[8];
    unsigned int nSize;                     // 0x10
};

struct Node_141340460;
struct Tagged_141340460
{
    Node_141340460* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_141340460& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_141340460 Load(Tagged_141340460* p)
{
    Tagged_141340460 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_141340460* p, Node_141340460* pNode, long long nTag, Tagged_141340460& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_141340460* p, Node_141340460* pNode, long long nTag)
{
    Tagged_141340460 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_141340460
{
    Tagged_141340460 tNext;                       // 0x00
    char aValue[0x20];                      // 0x10

    CharVector_140A60160* Value() { return (CharVector_140A60160*)aValue; }
};
struct Pool_140C1A7F0;
void* sub_0000000140C0BF80(Pool_140C1A7F0* pPool);   // 0x0000000140C0BF80

struct Queue_141340460
{
    alignas(16) Tagged_141340460 tTail;           // 0x00
    alignas(16) Tagged_141340460 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    Node_141340460* NewNode(const CharVector_140A60160& tValue)
    {
        Node_141340460* pNode;
        do
        {
            pNode = (Node_141340460*)sub_0000000140C0BF80((Pool_140C1A7F0*)aPool);
        } while (!pNode);
        new (pNode->Value()) CharVector_140A60160;
        sub_0000000140A60160(pNode->Value(), &tValue);
        return pNode;
    }
    void Link(Node_141340460* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_141340460 tTail = Load(&this->tTail);
            alignas(16) Tagged_141340460 tOldTail = tTail;
            alignas(16) Tagged_141340460 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_141340460 tOldNext = tNext;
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
    void Push(const Text_141340460& tText);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node).
// 0x0000000141340460
void Queue_141340460::Push(const Text_141340460& tText)
{
    const CharVector_140A60160 tValue(tText.pData, tText.pData + tText.nSize);
    Link(NewNode(tValue));
}
