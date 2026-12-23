
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620
// iblis: differs the same global, seen through the types this unit names

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_14132A1F0
{
    Node_14132A1F0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
};

struct Map_14132A1F0
{
    char unk0x00[0x38];
    unsigned long long nBuckets;            // 0x38
    Node_14132A1F0** pBuckets;              // 0x40
    unsigned long long nCount;              // 0x48

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    void sub_000000014132A1F0(unsigned long long nKey);
};

// Removes the key from the map (the owner-thread check is only a debug assert in this build).
// 0x000000014132A1F0
void Map_14132A1F0::sub_000000014132A1F0(unsigned long long nKey)
{
    Map_14132A1F0* pThis = this;
    unsigned long long nWanted = nKey;
    if ((*(Atomic<long long>*)&g_0000000141EBD620) && (*(Atomic<long long>*)&g_0000000141EBD620) != GetCurrentThreadId())
    {
    }
    if (!pThis->pBuckets)
        return;
    Node_14132A1F0** ppSlot = &pThis->pBuckets[Hash(nWanted) & (pThis->nBuckets - 1)];
    for (Node_14132A1F0* pNode = *ppSlot; pNode && nWanted != pNode->nKey; pNode = pNode->pNext)
        ppSlot = &pNode->pNext;
    Node_14132A1F0* pNode = *ppSlot;
    if (pNode)
    {
        Node_14132A1F0* pNext = pNode->pNext;
        sub_0000000140BB4BD0()->Free(pNode);
        *ppSlot = pNext;
        --pThis->nCount;
    }
}
