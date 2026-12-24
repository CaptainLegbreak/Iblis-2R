// iblis: std:c++17
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh, long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Node_140B915F0
{
    Node_140B915F0* pNext;                  // 0x00
};
struct alignas(16) Head_140B915F0
{
    Node_140B915F0* pTop;                   // 0x00
    long long nTag;                         // 0x08
};
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0
struct Pool140B90240;
void sub_0000000140B90240(Pool140B90240* pThis);   // 0x0000000140B90240
struct CharVector_1409ED420;
CharVector_1409ED420* sub_00000001409ED420(CharVector_1409ED420* pThis, const CharVector_1409ED420* pOther);   // 0x00000001409ED420
struct Bytes_1412BAC40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the storage is not owned

    Bytes_1412BAC40() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Bytes_1412BAC40()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            sub_0000000140B3AC60()->Free(pData);
            pData = nullptr;
        }
    }
    Bytes_1412BAC40& operator=(const Bytes_1412BAC40& t) { sub_00000001409ED420(reinterpret_cast<CharVector_1409ED420*>(this), reinterpret_cast<const CharVector_1409ED420*>(&t)); return *this; }
};
struct Stored_1412BAC40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned

    ~Stored_1412BAC40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
};
inline Head_140B915F0 Load_1412BAC40(Head_140B915F0* p)
{
    Head_140B915F0 tValue = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&tValue.pTop);
    return tValue;
}
struct Snapshot_1412BAC40
{
    Node_140B915F0* pTop;                   // 0x00
    long long nTag;                         // 0x08
};
inline Snapshot_1412BAC40 LoadPlain_1412BAC40(Head_140B915F0* p)
{
    Snapshot_1412BAC40 tValue = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&tValue.pTop);
    return tValue;
}
struct alignas(16) Node_1412BAC40 : Node_140B915F0
{
    long long nNextTag;                     // 0x08
    Stored_1412BAC40 tValue;                        // 0x10
};
// A queue between threads that takes no lock.
struct Queue_1412BAC40
{
    Head_140B915F0 tTail;                   // 0x00
    Head_140B915F0 tHead;                   // 0x10
    char aPool[0x10];                       // 0x20
    Head_140B915F0 tFree;                   // 0x30

    void Recycle(Node_1412BAC40* pNode)
    {
        pNode->tValue.~Stored_1412BAC40();
        if (pNode)
            sub_0000000140B915F0(&tFree, pNode);
    }
    bool Pop(Bytes_1412BAC40& tOut)
    {
        for (;;)
        {
            Head_140B915F0 tFirst = Load_1412BAC40(&tHead);
            Head_140B915F0 tExpectedHead = tFirst;
            Head_140B915F0 tLast = Load_1412BAC40(&tTail);
            Head_140B915F0 tExpectedTail = tLast;
            Snapshot_1412BAC40 tNext = LoadPlain_1412BAC40(reinterpret_cast<Head_140B915F0*>(tFirst.pTop));
            Snapshot_1412BAC40 tCheck = LoadPlain_1412BAC40(&tHead);
            if (tFirst.nTag != tCheck.nTag || tFirst.pTop != tCheck.pTop)
                continue;
            if (tFirst.pTop == tLast.pTop)
            {
                if (!tNext.pTop)
                    return false;
                _InterlockedCompareExchange128((long long volatile*)&tTail, tLast.nTag + 1, (long long)tNext.pTop, (long long*)&tExpectedTail.pTop);
                continue;
            }
            tOut = reinterpret_cast<const Bytes_1412BAC40&>(static_cast<Node_1412BAC40*>(tNext.pTop)->tValue);
            if (_InterlockedCompareExchange128((long long volatile*)&tHead, tFirst.nTag + 1, (long long)tNext.pTop, (long long*)&tExpectedHead.pTop))
            {
                Recycle(static_cast<Node_1412BAC40*>(tExpectedHead.pTop));
                return true;
            }
        }
    }
    void Clear()
    {
        Bytes_1412BAC40 tValue;
        while (Pop(tValue))
            ;
    }
};

// Drains the queue, hands the last node back to the free list, then destroys the pool of nodes.
// 0x00000001412BAC40
void sub_00000001412BAC40(Queue_1412BAC40* pThis)
{
    pThis->Clear();
    pThis->Recycle(static_cast<Node_1412BAC40*>(LoadPlain_1412BAC40(&pThis->tHead).pTop));
    sub_0000000140B90240(reinterpret_cast<Pool140B90240*>(pThis->aPool));
}
