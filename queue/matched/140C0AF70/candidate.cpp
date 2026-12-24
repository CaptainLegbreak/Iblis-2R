extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
// Destructor of a lock-free queue of shared pointers: pops what is left, releases the dummy node's value, returns the
// node to the node pool and destroys the pool.
#include <intrin.h>
inline long AtomicAdd(long* pValue, long nAdd)
{
    const long nOld = _InterlockedExchangeAdd(pValue, nAdd);
    return nOld + nAdd;
}

struct RefCount_140C0AF70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
    void Decwref()
    {
        if (AtomicAdd(&nWeaks, -1) == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (AtomicAdd(&nUses, -1) == 0)
        {
            Destroy();
            Decwref();
        }
    }
};
template<typename T>
struct SharedPtr_140C0AF70
{
    T* pPtr;
    RefCount_140C0AF70* pRep;
    SharedPtr_140C0AF70() : pPtr(nullptr), pRep(nullptr) {}
    ~SharedPtr_140C0AF70()
    {
        if (pRep)
            pRep->Decref();
    }
};
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

struct Item_140C0AF70;
struct Node_140C0C2C0
{
    Node_140C0C2C0* pNext;   // 0x00
};
struct __declspec(align(16)) Head_140C0C2C0
{
    Node_140C0C2C0* pTop;   // 0x00
    long long nTag;   // 0x08
};
void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode);   // 0x0000000140C0C2C0

struct Pool140C0AF10;
void sub_0000000140C0AF10(Pool140C0AF10* pThis);   // 0x0000000140C0AF10

struct QueueNode_140C0AF70
{
    void* pNext;                                    // 0x00
    void* pUnknown08;                               // 0x08
    SharedPtr_140C0AF70<Item_140C0AF70> spValue;        // 0x10
};

struct Queue_140C0AF70
{
    void* pUnknown00[2];                    // 0x00
    Head_140C0C2C0 tHead;                   // 0x10
    char aPool[0x10];                       // 0x20 (pool: its free list at 0x30)
    Head_140C0C2C0 tFree;                   // 0x30
// Not in the original source: noalias, for the callee below. It tells the compiler what the link knew from its body.
    __declspec(noalias) bool TryPop(SharedPtr_140C0AF70<Item_140C0AF70>* pOut);   // 0x0000000140C0C0F0
    void Destroy();
};

struct Pair_140C0AF70
{
    Node_140C0C2C0* pTop;
    long long nTag;
};
inline Node_140C0C2C0* LoadTop_140C0AF70(Head_140C0C2C0* pHead)
{
    Pair_140C0AF70 tHead = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tHead.pTop);
    return tHead.pTop;
}

// 0x0000000140C0AF70
void Queue_140C0AF70::Destroy()
{
    {
        SharedPtr_140C0AF70<Item_140C0AF70> spItem;
        while (TryPop(&spItem))
        {
        }
    }
    QueueNode_140C0AF70* pNode = (QueueNode_140C0AF70*)LoadTop_140C0AF70(&tHead);
    pNode->spValue.~SharedPtr_140C0AF70();
    sub_0000000140C0C2C0(&tFree, (Node_140C0C2C0*)pNode);
    sub_0000000140C0AF10((Pool140C0AF10*)aPool);
}
