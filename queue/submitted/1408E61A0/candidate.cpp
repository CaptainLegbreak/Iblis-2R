// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Counted_1408E6B70
{
    char ab0000[0x4688];                    // 0x0000
    std::atomic<long> nRefs;                // 0x4688
};

// A counted pointer.
struct Entry_1408E6B70
{
    Counted_1408E6B70* pObject;                     // 0x00

    Entry_1408E6B70(const Entry_1408E6B70& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    Entry_1408E6B70(Entry_1408E6B70&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_1408E6B70();   // 0x0000000140144890
};

struct Vector_1408E6B70
{
    Entry_1408E6B70* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1408E6B70* pNew = (Entry_1408E6B70*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1408E6B70), 0x10);
            Entry_1408E6B70* pOut = pNew;
            Entry_1408E6B70* pEnd = pData + nSize;
            for (Entry_1408E6B70* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1408E6B70(static_cast<Entry_1408E6B70&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1408E6B70* p = pData; p != pEnd; ++p)
                p->~Entry_1408E6B70();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1408E6B70& tValue);   // 0x00000001408E6B70
};


struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern _RTL_SRWLOCK_STUB g_0000000141E4EB90;   // 0x0000000141E4EB90
extern unsigned int g_0000000141F70414[];   // 0x0000000141F70414

struct Node_1408E61A0
{
    Node_1408E61A0* pParent;    // 0x00
    Node_1408E61A0* pLeft;      // 0x08
    Node_1408E61A0* pRight;     // 0x10
    char ab0018[0xD8 - 0x18];
    std::atomic<unsigned char> nKind;        // 0xD8
    char ab00D9[7];
    Entry_1408E6B70 tEntry;     // 0xE0
};

inline Node_1408E61A0* Increment_1408E61A0(Node_1408E61A0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        Node_1408E61A0* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}

struct Node_1408E82C0;
extern Node_1408E82C0* g_0000000141D0CC00;   // 0x0000000141D0CC00

struct FixedVector_1408E61A0 : Vector_1408E6B70
{
    alignas(8) char abBuffer[4 * sizeof(Entry_1408E6B70)];
    FixedVector_1408E61A0()
    {
        nSize = 0;
        pData = (Entry_1408E6B70*)abBuffer;
        nCapacity = 4;
        bNotOwned = 1;
    }
};

// Collects the counted pointers of the tree's nodes of kind 2 whose ids are set in the bit set.
// 0x00000001408E61A0
FixedVector_1408E61A0 sub_00000001408E61A0()
{
    AcquireSRWLockExclusive(&g_0000000141E4EB90);
    FixedVector_1408E61A0 tResult;
    // The tree's header node is the global: its parent is the root and its left the first node.
    Node_1408E61A0* pEnd = (Node_1408E61A0*)&g_0000000141D0CC00;
    for (Node_1408E61A0* pNode = pEnd->pLeft; pNode != pEnd; )
    {
        Entry_1408E6B70& tEntry = pNode->tEntry;
        unsigned long long nId = *(unsigned int*)tEntry.pObject;
        if ((g_0000000141F70414[nId >> 5] & (1u << (nId & 0x1F))) && pNode->nKind.load() == 2)
            tResult.PushBack(tEntry);
        pNode = Increment_1408E61A0(pNode);
    }
    ReleaseSRWLockExclusive(&g_0000000141E4EB90);
    return tResult;
}
