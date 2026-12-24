// Clears a paged pool of reference-counted items: drops each page's 512 references (destroying and freeing an item
// whose count reaches zero), frees every page and the page table, and frees the side buffer.
#include <intrin.h>

typedef void (*Free_0000000140779190)(void* pMemory, int nFlags);
extern Free_0000000140779190 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

inline void Free_140E7B090(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Item_140E7B090
{
    virtual void Destroy(int nFlags);
    volatile long nUses;
};

struct Pool_140E7B090
{
    Item_140E7B090*** pPages;           // 0x00
    void* pBuffer;                      // 0x08
    unsigned int nPages;                // 0x10

    void Clear();
};

// 0x0000000140E7B090
void Pool_140E7B090::Clear()
{
    if (!pPages)
        return;
    for (unsigned int i = 0; i < nPages; ++i)
    {
        Item_140E7B090** pPage = pPages[i];
        for (int j = 0; j < 0x200; ++j)
        {
            Item_140E7B090* pItem = pPage[j];
            if (pItem && _InterlockedExchangeAdd(&pItem->nUses, -1) == 1)
            {
                pItem->Destroy(0);
                Free_140E7B090(pItem);
            }
        }
        if (pPage)
            Free_140E7B090(pPage);
    }
    if (pPages)
        Free_140E7B090(pPages);
    pPages = nullptr;
    nPages = 0;
    if (pBuffer)
        Free_140E7B090(pBuffer);
    pBuffer = nullptr;
}
