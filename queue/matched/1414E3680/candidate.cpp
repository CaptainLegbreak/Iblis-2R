// Ported by tools/clone_port.py from the verified 0x00000001414E9570 (Tree_1414E96D0::Tree_1414E96D0): the same code once relocations are masked.
// 0x00000001414E9570  copy constructor of a tree of handles: clears, then copies the nodes with 0x00000001414E96D0 and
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

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1414E96D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Handle_1414E96D0
{
    void* pObject;                  // 0x00
    RefCount_1414E96D0* pControl;   // 0x08

    Handle_1414E96D0(const Handle_1414E96D0& tOther)
    {
        pObject = tOther.pObject;
        pControl = tOther.pControl;
        if (RefCount_1414E96D0* pRep = pControl)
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

struct Node_1414E96D0
{
    Node_1414E96D0* pParent;    // 0x00
    Node_1414E96D0* pLeft;      // 0x08
    Node_1414E96D0* pRight;     // 0x10
    char nColor;                // 0x18
    Handle_1414E96D0 tValue;    // 0x20
};

struct sub_00000001414E3680
{
    Node_1414E96D0* pRoot;          // 0x00
    Node_1414E96D0* pLeftmost;      // 0x08
    Node_1414E96D0* pRightmost;     // 0x10
    char nUnknown18;                // 0x18
    unsigned long long nCount;      // 0x20

    sub_00000001414E3680(const sub_00000001414E3680& tOther);
    Node_1414E96D0* CopyNode(const Node_1414E96D0* pSource, Node_1414E96D0* pParent);   // 0x00000001414E39C0
};

struct Node_14113ACC0;
void sub_000000014113ACC0(void* pTree, Node_14113ACC0* pNode);   // 0x000000014113ACC0

// 0x00000001414E3680
sub_00000001414E3680::sub_00000001414E3680(const sub_00000001414E3680& tOther)
{
    pRoot = nullptr;
    pLeftmost = (Node_1414E96D0*)this;
    pRightmost = (Node_1414E96D0*)this;
    nUnknown18 = 0;
    nCount = 0;
    if (this == &tOther)
        return;
    sub_000000014113ACC0(this, (Node_14113ACC0*)pRoot);
    pRoot = nullptr;
    pLeftmost = (Node_1414E96D0*)this;
    pRightmost = (Node_1414E96D0*)this;
    nCount = 0;
    if (!tOther.pRoot)
        return;
    pRoot = CopyNode(tOther.pRoot, (Node_1414E96D0*)this);
    Node_1414E96D0* pNode = pRoot;
    while (pNode->pLeft)
        pNode = pNode->pLeft;
    pLeftmost = pNode;
    pNode = pRoot;
    while (pNode->pRight)
        pNode = pNode->pRight;
    pRightmost = pNode;
    nCount = tOther.nCount;
}
