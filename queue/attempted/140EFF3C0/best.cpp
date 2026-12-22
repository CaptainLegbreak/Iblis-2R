// Clears a paged pool of reference-counted items: drops each page's 512 references (destroying and freeing an item
// whose count reaches zero), frees every page and the page table, and frees the side buffer.
#include <intrin.h>

typedef void (*Free_00000001407EA2B0)(void* pMemory, int nFlags);
extern Free_00000001407EA2B0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

inline void Free_140EFF3C0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Item_140EFF3C0
{
    virtual void Destroy(int nFlags);
    volatile long nUses;
};

struct Pool_140EFF3C0
{
    Item_140EFF3C0*** pPages;           // 0x00
    void* pBuffer;                      // 0x08
    unsigned int nPages;                // 0x10

    void Clear();
};

// 0x0000000140EFF3C0
void Pool_140EFF3C0::Clear()
{
    if (!pPages)
        return;
    for (unsigned int i = 0; i < nPages; ++i)
    {
        Item_140EFF3C0** pPage = pPages[i];
        for (int j = 0; j < 0x200; ++j)
        {
            Item_140EFF3C0* pItem = pPage[j];
            if (pItem && _InterlockedExchangeAdd(&pItem->nUses, -1) == 1)
            {
                pItem->Destroy(0);
                Free_140EFF3C0(pItem);
            }
        }
        if (pPage)
            Free_140EFF3C0(pPage);
    }
    if (pPages)
        Free_140EFF3C0(pPages);
    pPages = nullptr;
    nPages = 0;
    if (pBuffer)
        Free_140EFF3C0(pBuffer);
    pBuffer = nullptr;
}
