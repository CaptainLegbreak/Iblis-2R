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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Counted_140875740
{
    char ab0000[0x4688];                    // 0x0000
    std::atomic<long> nRefs;                // 0x4688
};

// A counted pointer.
struct Entry_140875740
{
    Counted_140875740* pObject;                     // 0x00

    Entry_140875740(const Entry_140875740& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    Entry_140875740(Entry_140875740&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
    ~Entry_140875740();   // 0x000000014011F490
};

struct Vector_140875740
{
    Entry_140875740* pData;                         // 0x00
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
            Entry_140875740* pNew = (Entry_140875740*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140875740), 0x10);
            Entry_140875740* pOut = pNew;
            Entry_140875740* pEnd = pData + nSize;
            for (Entry_140875740* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140875740(static_cast<Entry_140875740&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140875740* p = pData; p != pEnd; ++p)
                p->~Entry_140875740();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_140875740& tValue);   // 0x0000000140875740
};


struct _RTL_SRWLOCK_STUB { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* SRWLock);
extern _RTL_SRWLOCK_STUB g_0000000141D5F8E0;   // 0x0000000141D5F8E0
extern unsigned int g_0000000141E81174[];   // 0x0000000141E81174

struct Node_140874D70
{
    Node_140874D70* pParent;    // 0x00
    Node_140874D70* pLeft;      // 0x08
    Node_140874D70* pRight;     // 0x10
    char ab0018[0xD8 - 0x18];
    std::atomic<unsigned char> nKind;        // 0xD8
    char ab00D9[7];
    Entry_140875740 tEntry;     // 0xE0
};

inline Node_140874D70* Increment_140874D70(Node_140874D70* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        Node_140874D70* pParent = pNode->pParent;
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

struct Node_140876E90;
extern Node_140876E90* g_0000000141C1DA30;   // 0x0000000141C1DA30

struct FixedVector_140874D70 : Vector_140875740
{
    alignas(8) char abBuffer[4 * sizeof(Entry_140875740)];
    FixedVector_140874D70()
    {
        nSize = 0;
        pData = (Entry_140875740*)abBuffer;
        nCapacity = 4;
        bNotOwned = 1;
    }
};

// Collects the counted pointers of the tree's nodes of kind 2 whose ids are set in the bit set.
// 0x0000000140874D70
FixedVector_140874D70 sub_0000000140874D70()
{
    AcquireSRWLockExclusive(&g_0000000141D5F8E0);
    FixedVector_140874D70 tResult;
    // The tree's header node is the global: its parent is the root and its left the first node.
    Node_140874D70* pEnd = (Node_140874D70*)&g_0000000141C1DA30;
    for (Node_140874D70* pNode = pEnd->pLeft; pNode != pEnd; )
    {
        Entry_140875740& tEntry = pNode->tEntry;
        unsigned long long nId = *(unsigned int*)tEntry.pObject;
        if ((g_0000000141E81174[nId >> 5] & (1u << (nId & 0x1F))) && pNode->nKind.load() == 2)
            tResult.PushBack(tEntry);
        pNode = Increment_140874D70(pNode);
    }
    ReleaseSRWLockExclusive(&g_0000000141D5F8E0);
    return tResult;
}
