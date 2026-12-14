// 0x0000000141079970  frees every element of a pointer array, then the array and a second buffer, and empties
// the container.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

inline void FreeMemory_141079970(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct PointerArray_141079970
{
    void** ppItems;                 // 0x00
    void* pBuffer;                  // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14
};

// 0x0000000141079970
void sub_0000000141079970(PointerArray_141079970* pArray)
{
    if (pArray->ppItems == nullptr)
        return;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
    {
        void* pItem = pArray->ppItems[i];
        if (pItem != nullptr)
            FreeMemory_141079970(pItem);
    }
    if (pArray->ppItems != nullptr)
        FreeMemory_141079970(pArray->ppItems);
    pArray->ppItems = nullptr;
    if (pArray->pBuffer != nullptr)
        FreeMemory_141079970(pArray->pBuffer);
    pArray->pBuffer = nullptr;
    pArray->nCount = 0;
    pArray->nCapacity = 0;
}
