// Ported by tools/clone_port.py from the verified 0x000000014145AF40 (Tree_14145B0A0::Tree_14145B0A0): the same code once relocations are masked.
// 0x000000014145AF40  copy constructor of a tree of handles: clears, then copies the nodes with 0x000000014145B0A0 and
// finds the leftmost and rightmost nodes.

#include <new>

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_14145B0A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_14145B0A0
{
    void* pObject;                  // 0x00
    RefCount_14145B0A0* pControl;   // 0x08

    Handle_14145B0A0(const Handle_14145B0A0& tOther)
    {
        pObject = tOther.pObject;
        pControl = tOther.pControl;
        if (RefCount_14145B0A0* pRep = pControl)
        {
            long nCount = pRep->nUses;
            for (;;)
            {
                if (nCount == 0)
                {
                    pObject = nullptr;
                    break;
                }
                long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                    break;
                nCount = nOld;
            }
        }
    }
};

struct Node_14145B0A0
{
    Node_14145B0A0* pParent;    // 0x00
    Node_14145B0A0* pLeft;      // 0x08
    Node_14145B0A0* pRight;     // 0x10
    char nColor;                // 0x18
    Handle_14145B0A0 tValue;    // 0x20
};

struct sub_0000000141455050
{
    Node_14145B0A0* pRoot;          // 0x00
    Node_14145B0A0* pLeftmost;      // 0x08
    Node_14145B0A0* pRightmost;     // 0x10
    char nUnknown18;                // 0x18
    unsigned long long nCount;      // 0x20

    sub_0000000141455050(const sub_0000000141455050& tOther);
    Node_14145B0A0* CopyNode(const Node_14145B0A0* pSource, Node_14145B0A0* pParent);   // 0x0000000141455390
};

struct Node_1410B6680;
void sub_00000001410B6680(void* pTree, Node_1410B6680* pNode);   // 0x00000001410B6680

// 0x0000000141455050
sub_0000000141455050::sub_0000000141455050(const sub_0000000141455050& tOther)
{
    pRoot = nullptr;
    pLeftmost = (Node_14145B0A0*)this;
    pRightmost = (Node_14145B0A0*)this;
    nUnknown18 = 0;
    nCount = 0;
    if (this == &tOther)
        return;
    sub_00000001410B6680(this, (Node_1410B6680*)pRoot);
    pRoot = nullptr;
    pLeftmost = (Node_14145B0A0*)this;
    pRightmost = (Node_14145B0A0*)this;
    nCount = 0;
    if (!tOther.pRoot)
        return;
    pRoot = CopyNode(tOther.pRoot, (Node_14145B0A0*)this);
    Node_14145B0A0* pNode = pRoot;
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    pLeftmost = pNode;
    pNode = pRoot;
    while (pNode->pRight)
        pNode = pNode->pRight;
    pRightmost = pNode;
    nCount = tOther.nCount;
}
