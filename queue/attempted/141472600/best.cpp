// Deep-copies a binary tree of nodes, each holding two strings and a weak reference, under a new parent.
// The weak reference is copied as a strong lock: its use count goes up only while it is still nonzero.

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct Allocator_141472600;
typedef void* (*AllocFn_141472600)(Allocator_141472600* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_141472600
{
    void* pfnSlot0;
    AllocFn_141472600 pfnAlloc;             // 0x08
};
struct Allocator_141472600
{
    AllocatorVtbl_141472600* pVtbl;
};

struct RefCount_141472600
{
    void** pVtbl;                           // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Node_141472600
{
    Node_141472600* pParent;                // 0x00
    Node_141472600* pLeft;                  // 0x08
    Node_141472600* pRight;                 // 0x10
    unsigned char nColor;                   // 0x18
    char aUnk0x19[0x07];
    String_1400357E0 strKey;                // 0x20
    char aUnk0x38[0x10];
    String_1400357E0 strValue;              // 0x48
    char aUnk0x60[0x10];
    void* pObject;                          // 0x70
    RefCount_141472600* pRep;               // 0x78
};

Allocator_141472600* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator returns its own interface type; the slot is read into a register before the call
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x0000000141472600
Node_141472600* sub_0000000141472600(void* pTree, Node_141472600* pSource, Node_141472600* pParent)
{
    if (!pSource)
        return nullptr;

    Allocator_141472600* pAllocator = sub_0000000140B3AC60();
    AllocFn_141472600 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Node_141472600* pNode = (Node_141472600*)pfnAlloc(pAllocator, sizeof(Node_141472600), 0x10);
    sub_000000014005CDB0(&pNode->strKey, pSource->strKey.pData, pSource->strKey.nSize);
    sub_000000014005CDB0(&pNode->strValue, pSource->strValue.pData, pSource->strValue.nSize);
    pNode->pObject = pSource->pObject;
    RefCount_141472600* pRep = pSource->pRep;
    pNode->pRep = pRep;
    if (pRep)
    {
        long nCount = pRep->nUses;
        for (;;)
        {
            if (nCount == 0)
            {
                pNode->pObject = nullptr;
                break;
            }
            long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
            if (nOld == nCount)
                break;
            nCount = nOld;
        }
    }
    pNode->pParent = pParent;
    pNode->pLeft = sub_0000000141472600(pTree, pSource->pLeft, pNode);
    pNode->pRight = sub_0000000141472600(pTree, pSource->pRight, pNode);
    pNode->nColor = pSource->nColor;
    return pNode;
}
