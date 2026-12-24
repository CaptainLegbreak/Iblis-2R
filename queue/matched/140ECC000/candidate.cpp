typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140ECC000(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Element_140ECC000
{
    char pad00[0x8];
    char member08[0x10];   // 0x08
};

void sub_0000000140777760(void* pThis);   // 0x0000000140777760

struct Array_140ECC000
{
    Element_140ECC000* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element, then frees the storage.
// 0x0000000140ECC000
void sub_0000000140ECC000(Array_140ECC000* pThis)
{
    if (!pThis->pData)
        return;
    unsigned int nCount = pThis->nCount;
    Element_140ECC000* pEnd = pThis->pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        sub_0000000140777760(pEnd[i].member08);
    if (pThis->pData)
    {
        Free_140ECC000(pThis->pData);
        pThis->pData = nullptr;
    }
}
