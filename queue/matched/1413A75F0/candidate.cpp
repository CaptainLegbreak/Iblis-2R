typedef int (*Compare)(void* pContext, const void* pLeft, const void* pRight);
typedef void* (*AllocFn)(void* pContext, unsigned long long nSize);
typedef void (*FreeFn)(void* pContext, void* pBlock);
extern AllocFn g_0000000141E791D0;   // 0x0000000141E791D0
extern FreeFn g_0000000141E791E8;   // 0x0000000141E791E8
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern char g_00000001416003A0[];   // 0x00000001416003A0

void* sub_00000001414F7728(unsigned long long nSize);   // 0x00000001414F7728
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to the allocator takes a size and returns the block
void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the verified declaration is a placeholder void(); this jump thunk to free takes the block

static const int kMinQuickSort = 9;
static const int kStackItemSize = 200;

union AlignedMemory
{
    long nAlign;
    double fAlign;
    void* pAlign;
};

void sub_00000001413A71F0(char* pBase, int nCount, int nSize, Compare pfnCompare, void* pContext, void* pTemp);   // 0x00000001413A71F0
void sub_00000001413A73A0(char* pArray, int nStart, int nLimit, int nSize, Compare pfnCompare, void* pContext, void* pMiddle, void* pSwap);   // 0x00000001413A73A0

static __forceinline void* Allocate(unsigned long long nSize)
{
    if (nSize > 0)
    {
        if (g_0000000141E791D0)
            return (*g_0000000141E791D0)(g_0000000141E791E0, nSize);
        else
            return sub_00000001414F7728(nSize);
    }
    else
    {
        return (void*)g_00000001416003A0;
    }
}

static __forceinline void Free(void* pBlock)
{
    if (pBlock != g_00000001416003A0)
    {
        if (g_0000000141E791E8)
            (*g_0000000141E791E8)(g_0000000141E791E0, pBlock);
        else
            sub_00000001414E8158(pBlock);
    }
}

static __forceinline void InsertionSort(char* pArray, int nLength, int nItemSize, Compare pfnCompare, void* pContext, int* pStatus)
{
    AlignedMemory aItem[kStackItemSize / sizeof(AlignedMemory) + 1];
    void* pItem;

    if (nItemSize <= kStackItemSize)
    {
        pItem = aItem;
    }
    else
    {
        pItem = Allocate(nItemSize);
        if (pItem == nullptr)
        {
            *pStatus = 7;
            return;
        }
    }

    sub_00000001413A71F0(pArray, nLength, nItemSize, pfnCompare, pContext, pItem);

    if (pItem != aItem)
        Free(pItem);
}

static __forceinline void QuickSort(char* pArray, int nLength, int nItemSize, Compare pfnCompare, void* pContext, int* pStatus)
{
    AlignedMemory aItems[(2 * kStackItemSize) / sizeof(AlignedMemory) + 1];
    void* pItems;

    if (nItemSize <= kStackItemSize)
    {
        pItems = aItems;
    }
    else
    {
        pItems = Allocate(2 * nItemSize);
        if (pItems == nullptr)
        {
            *pStatus = 7;
            return;
        }
    }

    sub_00000001413A73A0(pArray, 0, nLength, nItemSize, pfnCompare, pContext, pItems, (char*)pItems + nItemSize);

    if (pItems != aItems)
        Free(pItems);
}

// Sorts an array: short ones by insertion, others by quicksort, with the scratch items on the stack when they fit there.
// 0x00000001413A75F0
void sub_00000001413A75F0(void* pArray, int nLength, int nItemSize, Compare pfnCompare, void* pContext, bool, int* pStatus)
{
    if (pStatus == nullptr || *pStatus > 0)
        return;
    if ((nLength > 0 && pArray == nullptr) || nLength < 0 || pfnCompare == nullptr)
    {
        *pStatus = 1;
        return;
    }

    if (nLength <= 1)
        return;
    else if (nLength >= kMinQuickSort)
        QuickSort((char*)pArray, nLength, nItemSize, pfnCompare, pContext, pStatus);
    else
        InsertionSort((char*)pArray, nLength, nItemSize, pfnCompare, pContext, pStatus);
}
