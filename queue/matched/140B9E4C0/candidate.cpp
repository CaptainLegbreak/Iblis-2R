// Destructor of a lock-free queue of {id, string} entries: pops what is left, frees the dummy node's string, returns
// the node to the node pool and destroys the pool.
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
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

struct Node_140B915F0
{
    Node_140B915F0* pNext;   // 0x00
};
struct __declspec(align(16)) Head_140B915F0
{
    Node_140B915F0* pTop;   // 0x00
    long long nTag;   // 0x08
};
void sub_0000000140B915F0(Head_140B915F0* pHead, Node_140B915F0* pNode);   // 0x0000000140B915F0
struct Pool140B90240;
void sub_0000000140B90240(Pool140B90240* pThis);   // 0x0000000140B90240

struct String_140B9E4C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18
    String_140B9E4C0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000000Full;
        aBuffer[0] = 0;
    }
    ~String_140B9E4C0()
    {
        if (nCapacity >= 0)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Entry_140B9E4C0
{
    int nId;                                // 0x00
    void* pUnknown08;                       // 0x08
    String_140B9E4C0 tText;                 // 0x10
    Entry_140B9E4C0() : nId(0) {}
};

struct QueueNode_140B9E4C0
{
    void* pNext;                            // 0x00
    void* pUnknown08;                       // 0x08
    Entry_140B9E4C0 tValue;                 // 0x10
};

struct Pair_140B9E4C0
{
    Node_140B915F0* pTop;
    long long nTag;
};
inline Node_140B915F0* LoadTop_140B9E4C0(Head_140B915F0* pHead)
{
    Pair_140B9E4C0 tHead = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tHead.pTop);
    return tHead.pTop;
}

struct Queue_140B9E4C0
{
    void* pUnknown00[2];                    // 0x00
    Head_140B915F0 tHead;                   // 0x10
    char aPool[0x10];                       // 0x20 (pool: its free list at 0x30)
    Head_140B915F0 tFree;                   // 0x30
    bool TryPop(Entry_140B9E4C0* pOut);     // 0x0000000140B9E5D0
    void Destroy();
};

// 0x0000000140B9E4C0
void Queue_140B9E4C0::Destroy()
{
    {
        Entry_140B9E4C0 tEntry;
        while (TryPop(&tEntry))
        {
        }
    }
    QueueNode_140B9E4C0* pNode = (QueueNode_140B9E4C0*)LoadTop_140B9E4C0(&tHead);
    pNode->tValue.tText.~String_140B9E4C0();
    if (pNode)
        sub_0000000140B915F0(&tFree, (Node_140B915F0*)pNode);
    sub_0000000140B90240((Pool140B90240*)aPool);
}
