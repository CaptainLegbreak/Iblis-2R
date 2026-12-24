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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Node_140C0C2C0
{
    Node_140C0C2C0* pNext;                  // 0x00
};
struct alignas(16) Head_140C0C2C0
{
    Node_140C0C2C0* pTop;                   // 0x00
    long long nTag;                         // 0x08
};
void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0
struct Pool140C0AF10;
void sub_0000000140C0AF10(Pool140C0AF10* pThis);   // 0x0000000140C0AF10
struct CharVector_140A60160;
CharVector_140A60160* sub_0000000140A60160(CharVector_140A60160* pThis, const CharVector_140A60160* pOther);   // 0x0000000140A60160
struct Bytes_1413416E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the storage is not owned

    Bytes_1413416E0() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~Bytes_1413416E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            sub_0000000140BB4BD0()->Free(pData);
            pData = nullptr;
        }
    }
    Bytes_1413416E0& operator=(const Bytes_1413416E0& t) { sub_0000000140A60160(reinterpret_cast<CharVector_140A60160*>(this), reinterpret_cast<const CharVector_140A60160*>(&t)); return *this; }
};
struct Stored_1413416E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the storage is not owned

    ~Stored_1413416E0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = nullptr;
        }
    }
};
inline Head_140C0C2C0 Load_1413416E0(Head_140C0C2C0* p)
{
    Head_140C0C2C0 tValue = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&tValue.pTop);
    return tValue;
}
struct Snapshot_1413416E0
{
    Node_140C0C2C0* pTop;                   // 0x00
    long long nTag;                         // 0x08
};
inline Snapshot_1413416E0 LoadPlain_1413416E0(Head_140C0C2C0* p)
{
    Snapshot_1413416E0 tValue = {};
    _InterlockedCompareExchange128((long long volatile*)p, 0, 0, (long long*)&tValue.pTop);
    return tValue;
}
struct alignas(16) Node_1413416E0 : Node_140C0C2C0
{
    long long nNextTag;                     // 0x08
    Stored_1413416E0 tValue;                        // 0x10
};
// A queue between threads that takes no lock.
struct Queue_1413416E0
{
    Head_140C0C2C0 tTail;                   // 0x00
    Head_140C0C2C0 tHead;                   // 0x10
    char aPool[0x10];                       // 0x20
    Head_140C0C2C0 tFree;                   // 0x30

    void Recycle(Node_1413416E0* pNode)
    {
        pNode->tValue.~Stored_1413416E0();
        if (pNode)
            sub_0000000140C0C2C0(&tFree, pNode);
    }
    bool Pop(Bytes_1413416E0& tOut)
    {
        for (;;)
        {
            Head_140C0C2C0 tFirst = Load_1413416E0(&tHead);
            Head_140C0C2C0 tExpectedHead = tFirst;
            Head_140C0C2C0 tLast = Load_1413416E0(&tTail);
            Head_140C0C2C0 tExpectedTail = tLast;
            Snapshot_1413416E0 tNext = LoadPlain_1413416E0(reinterpret_cast<Head_140C0C2C0*>(tFirst.pTop));
            Snapshot_1413416E0 tCheck = LoadPlain_1413416E0(&tHead);
            if (tFirst.nTag != tCheck.nTag || tFirst.pTop != tCheck.pTop)
                continue;
            if (tFirst.pTop == tLast.pTop)
            {
                if (!tNext.pTop)
                    return false;
                _InterlockedCompareExchange128((long long volatile*)&tTail, tLast.nTag + 1, (long long)tNext.pTop, (long long*)&tExpectedTail.pTop);
                continue;
            }
            tOut = reinterpret_cast<const Bytes_1413416E0&>(static_cast<Node_1413416E0*>(tNext.pTop)->tValue);
            if (_InterlockedCompareExchange128((long long volatile*)&tHead, tFirst.nTag + 1, (long long)tNext.pTop, (long long*)&tExpectedHead.pTop))
            {
                Recycle(static_cast<Node_1413416E0*>(tExpectedHead.pTop));
                return true;
            }
        }
    }
    void Clear()
    {
        Bytes_1413416E0 tValue;
        while (Pop(tValue))
            ;
    }
};

// Drains the queue, hands the last node back to the free list, then destroys the pool of nodes.
// 0x00000001413416E0
void sub_00000001413416E0(Queue_1413416E0* pThis)
{
    pThis->Clear();
    pThis->Recycle(static_cast<Node_1413416E0*>(LoadPlain_1413416E0(&pThis->tHead).pTop));
    sub_0000000140C0AF10(reinterpret_cast<Pool140C0AF10*>(pThis->aPool));
}
