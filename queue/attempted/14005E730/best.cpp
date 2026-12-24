// When started: resets the pools, then empties the loader's two tables (the second's entries drop their weak
// references), resetting the member between them under the loader's lock, and finally deletes the loader's
// first critical section.
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);   // 0x000000014154E860
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);   // 0x000000014154E858
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);  // 0x000000014154EA40

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Pools;
Pools* sub_0000000140750C80();   // 0x0000000140750C80
void sub_0000000140750BF0(Pools* pPools);   // 0x0000000140750BF0
void* sub_0000000140749CE0();   // 0x0000000140749CE0
void sub_00000001405DF770(void* pMember);   // 0x00000001405DF770

class RefCount_000000014006BF60
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Node_14005E730
{
    Node_14005E730* pNext;  // 0x00
};

// A node that holds a weak reference.
struct WeakNode_14005E730
{
    WeakNode_14005E730* pNext;                  // 0x00
    char pad08[0x18 - 0x08];
    RefCount_000000014006BF60* pRefCount;       // 0x18
};

inline void DestroyNode_14005E730(Node_14005E730* pNode)
{
    sub_0000000140B3AC60()->Free(pNode);
}

inline void DestroyNode_14005E730(WeakNode_14005E730* pNode)
{
    RefCount_000000014006BF60* pCount = pNode->pRefCount;
    if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
        pCount->DeleteThis();
    sub_0000000140B3AC60()->Free(pNode);
}

template <class TNode>
struct Table_14005E730
{
    unsigned long long nBuckets;        // 0x00
    TNode** ppBuckets;                  // 0x08
    unsigned long long nSize;           // 0x10

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                TNode* pNode = ppBuckets[i];
                while (pNode)
                {
                    TNode* pNext = pNode->pNext;
                    DestroyNode_14005E730(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Loader_14005E730
{
    char aCriticalSection[0x28];                        // 0x00
    Table_14005E730<WeakNode_14005E730> tWeak;          // 0x28
    char pad40[0x48 - 0x40];
    char aLock[0x28];                                   // 0x48
    char pad70[0x80 - 0x70];
    Table_14005E730<Node_14005E730> tNodes;             // 0x80
    char pad98[0xA0 - 0x98];
    char tMemberA0[8];                                  // 0xA0

    __forceinline void Reset()
    {
        EnterCriticalSection(aLock);
        tNodes.Clear();
        sub_00000001405DF770(tMemberA0);
        LeaveCriticalSection(aLock);
        tWeak.Clear();
        DeleteCriticalSection(aCriticalSection);
    }
};

struct State_14005E730
{
    bool b00;               // 0x00
    bool bStarted;          // 0x01
};

// 0x000000014005E730
void sub_000000014005E730(State_14005E730* pState)
{
    if (!pState->bStarted)
        return;
    sub_0000000140750BF0(sub_0000000140750C80());
    static_cast<Loader_14005E730*>(sub_0000000140749CE0())->Reset();
}
