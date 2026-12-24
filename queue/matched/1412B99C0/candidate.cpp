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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1400E8220;
void sub_00000001400E8580(Array_1400E8220* pArray, const char* pFirst, const char* pLast);   // 0x00000001400E8580
struct CharVector_1409ED420
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    CharVector_1409ED420() : pData(nullptr), nSize(0), nCapacity(0), bNotOwned(0) {}
    CharVector_1409ED420(const char* pFirst, const char* pLast) : CharVector_1409ED420()
    {
        sub_00000001400E8580((Array_1400E8220*)this, pFirst, pLast);
    }
    ~CharVector_1409ED420()
    {
        if (!bNotOwned)
        {
            IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
            pAllocator->Free(pData);
        }
    }
};
CharVector_1409ED420* sub_00000001409ED420(CharVector_1409ED420* pThis, const CharVector_1409ED420* pOther);   // 0x00000001409ED420

struct Text_1412B99C0
{
    const char* pData;                      // 0x00
    char aUnknown08[8];
    unsigned int nSize;                     // 0x10
};

struct Node_1412B99C0;
struct Tagged_1412B99C0
{
    Node_1412B99C0* pNode;                        // 0x00
    long long nTag;                         // 0x08

    bool operator==(const Tagged_1412B99C0& t) const { return nTag == t.nTag && pNode == t.pNode; }
};

inline Tagged_1412B99C0 Load(Tagged_1412B99C0* p)
{
    Tagged_1412B99C0 t = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&t);
    return t;
}
inline bool CompareExchange(Tagged_1412B99C0* p, Node_1412B99C0* pNode, long long nTag, Tagged_1412B99C0& tExpected)
{
    return _InterlockedCompareExchange128((long long volatile*)p, nTag, (long long)pNode, (long long*)&tExpected) != 0;
}
inline void Store(Tagged_1412B99C0* p, Node_1412B99C0* pNode, long long nTag)
{
    Tagged_1412B99C0 tOld = *p;
    while (!CompareExchange(p, pNode, nTag, tOld))
    {
    }
}

struct alignas(16) Node_1412B99C0
{
    Tagged_1412B99C0 tNext;                       // 0x00
    char aValue[0x20];                      // 0x10

    CharVector_1409ED420* Value() { return (CharVector_1409ED420*)aValue; }
};
struct Pool_140B9FB20;
void* sub_0000000140B912B0(Pool_140B9FB20* pPool);   // 0x0000000140B912B0

struct Queue_1412B99C0
{
    alignas(16) Tagged_1412B99C0 tTail;           // 0x00
    alignas(16) Tagged_1412B99C0 tHead;           // 0x10
    char aPool[0x10];                       // 0x20

    Node_1412B99C0* NewNode(const CharVector_1409ED420& tValue)
    {
        Node_1412B99C0* pNode;
        do
        {
            pNode = (Node_1412B99C0*)sub_0000000140B912B0((Pool_140B9FB20*)aPool);
        } while (!pNode);
        new (pNode->Value()) CharVector_1409ED420;
        sub_00000001409ED420(pNode->Value(), &tValue);
        return pNode;
    }
    void Link(Node_1412B99C0* pNode)
    {
        Store(&pNode->tNext, nullptr, 0);
        for (;;)
        {
            alignas(16) Tagged_1412B99C0 tTail = Load(&this->tTail);
            alignas(16) Tagged_1412B99C0 tOldTail = tTail;
            alignas(16) Tagged_1412B99C0 tNext = Load(&tTail.pNode->tNext);
            alignas(16) Tagged_1412B99C0 tOldNext = tNext;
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
    void Push(const Text_1412B99C0& tText);
};

// Pushes a value on a lock-free first-in first-out queue (Michael and Scott, with tagged pointers and a dummy node).
// 0x00000001412B99C0
void Queue_1412B99C0::Push(const Text_1412B99C0& tText)
{
    const CharVector_1409ED420 tValue(tText.pData, tText.pData + tText.nSize);
    Link(NewNode(tValue));
}
