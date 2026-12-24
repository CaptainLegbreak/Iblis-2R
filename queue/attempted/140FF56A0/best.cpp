// 0x0000000140FF56A0  frees every element of a pointer array, then the array and a second buffer, and empties
// the container.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

inline void FreeMemory_140FF56A0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct PointerArray_140FF56A0
{
    void** ppItems;                 // 0x00
    void* pBuffer;                  // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14
};

// 0x0000000140FF56A0
void sub_0000000140FF56A0(PointerArray_140FF56A0* pArray)
{
    if (pArray->ppItems == nullptr)
        return;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        void* pItem = pArray->ppItems[i];
        if (pItem != nullptr)
            FreeMemory_140FF56A0(pItem);
    }
    if (pArray->ppItems != nullptr)
        FreeMemory_140FF56A0(pArray->ppItems);
    pArray->ppItems = nullptr;
    if (pArray->pBuffer != nullptr)
        FreeMemory_140FF56A0(pArray->pBuffer);
    pArray->pBuffer = nullptr;
    pArray->nCount = 0;
    pArray->nCapacity = 0;
}
