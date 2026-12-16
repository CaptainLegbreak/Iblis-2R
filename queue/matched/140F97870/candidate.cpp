typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F97870(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Holder_140F97210
{
    char pad00[0x18];                         // the counted holder that 0x140F97210 destroys
};

void sub_0000000140F97210(Holder_140F97210* pElement);   // 0x0000000140F97210

struct Array_140F97870
{
    Holder_140F97210* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element, then frees the storage.
// 0x0000000140F97870
void sub_0000000140F97870(Array_140F97870* pThis)
{
    if (!pThis->pData)
        return;
    unsigned int nCount = pThis->nCount;
    Holder_140F97210* pEnd = pThis->pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        sub_0000000140F97210(&pEnd[i]);
    if (pThis->pData)
    {
        Free_140F97870(pThis->pData);
        pThis->pData = nullptr;
    }
}
