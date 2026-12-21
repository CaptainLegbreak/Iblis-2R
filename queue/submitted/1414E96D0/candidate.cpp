// iblis: std:c++17
// 0x00000001414E96D0  copies a binary tree node and, recursively, its children; the node's handle is copied as a
// strong reference that is dropped when the object has already gone.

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

struct Tree_1414E96D0
{
    Node_1414E96D0* CopyNode(const Node_1414E96D0* pSource, Node_1414E96D0* pParent);
};

// 0x00000001414E96D0
Node_1414E96D0* Tree_1414E96D0::CopyNode(const Node_1414E96D0* pSource, Node_1414E96D0* pParent)
{
    if (!pSource)
        return nullptr;
    Node_1414E96D0* pNode = (Node_1414E96D0*)sub_0000000140BB4BD0()->Allocate(sizeof(Node_1414E96D0), 0x10);
    new (&pNode->tValue) Handle_1414E96D0(pSource->tValue);
    pNode->pParent = pParent;
    pNode->pLeft = CopyNode(pSource->pLeft, pNode);
    pNode->pRight = CopyNode(pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
