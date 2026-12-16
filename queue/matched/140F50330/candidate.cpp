typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F50330(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Element_140F50330
{
    char pad00[0x8];
    char member08[0x10];   // 0x08
};

void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880

struct Array_140F50330
{
    Element_140F50330* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element, then frees the storage.
// 0x0000000140F50330
void sub_0000000140F50330(Array_140F50330* pThis)
{
    if (!pThis->pData)
        return;
    unsigned int nCount = pThis->nCount;
    Element_140F50330* pEnd = pThis->pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        sub_00000001407E8880(pEnd[i].member08);
    if (pThis->pData)
    {
        Free_140F50330(pThis->pData);
        pThis->pData = nullptr;
    }
}
