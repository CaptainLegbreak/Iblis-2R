typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140FC6810(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Element_140FC6810
{
    void* pBuffer;     // 0x00
    char pad08[0x50];

    void Release()
    {
        if (pBuffer)
        {
            Free_140FC6810(pBuffer);
            pBuffer = nullptr;
        }
    }
};

struct Array_140FC6810
{
    Element_140FC6810* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element, then frees the storage.
// 0x0000000140FC6810
void sub_0000000140FC6810(Array_140FC6810* pThis)
{
    if (pThis->pData)
    {
        unsigned int nCount = pThis->nCount;
        Element_140FC6810* pEnd = pThis->pData + nCount;
        for (int i = -(int)nCount; i < 0; ++i)
            pEnd[i].Release();
        if (pThis->pData)
        {
            Free_140FC6810(pThis->pData);
            pThis->pData = nullptr;
        }
    }
}
