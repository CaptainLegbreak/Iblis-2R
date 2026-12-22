// When started: resets the pools, then empties the loader's two tables (the second's entries drop their weak
// references), resetting the member between them under the loader's lock, and finally deletes the loader's
// first critical section.
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);   // 0x00000001415DC898
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);   // 0x00000001415DC818
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);  // 0x00000001415DCA58

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Pools;
Pools* sub_00000001407C14D0();   // 0x00000001407C14D0
void sub_00000001407C1440(Pools* pPools);   // 0x00000001407C1440
void* sub_00000001407B9990();   // 0x00000001407B9990
void sub_000000014064F090(void* pMember);   // 0x000000014064F090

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

struct Node_14005E830
{
    Node_14005E830* pNext;  // 0x00
};

// A node that holds a weak reference.
struct WeakNode_14005E830
{
    WeakNode_14005E830* pNext;                  // 0x00
    char pad08[0x18 - 0x08];
    RefCount_000000014006BF60* pRefCount;       // 0x18
};

inline void DestroyNode_14005E830(Node_14005E830* pNode)
{
    sub_0000000140BB4BD0()->Free(pNode);
}

inline void DestroyNode_14005E830(WeakNode_14005E830* pNode)
{
    RefCount_000000014006BF60* pCount = pNode->pRefCount;
    if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
        pCount->DeleteThis();
    sub_0000000140BB4BD0()->Free(pNode);
}

template <class TNode>
struct Table_14005E830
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
                    DestroyNode_14005E830(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Loader_14005E830
{
    char aCriticalSection[0x28];                        // 0x00
    Table_14005E830<WeakNode_14005E830> tWeak;          // 0x28
    char pad40[0x48 - 0x40];
    char aLock[0x28];                                   // 0x48
    char pad70[0x80 - 0x70];
    Table_14005E830<Node_14005E830> tNodes;             // 0x80
    char pad98[0xA0 - 0x98];
    char tMemberA0[8];                                  // 0xA0

    __forceinline void Reset()
    {
        EnterCriticalSection(aLock);
        tNodes.Clear();
        sub_000000014064F090(tMemberA0);
        LeaveCriticalSection(aLock);
        tWeak.Clear();
        DeleteCriticalSection(aCriticalSection);
    }
};

struct State_14005E830
{
    bool b00;               // 0x00
    bool bStarted;          // 0x01
};

// 0x000000014005E830
void sub_000000014005E830(State_14005E830* pState)
{
    if (!pState->bStarted)
        return;
    sub_00000001407C1440(sub_00000001407C14D0());
    static_cast<Loader_14005E830*>(sub_00000001407B9990())->Reset();
}
