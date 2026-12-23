typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_1410E2520(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_1410E25C0
{
    char pad00[0x60];
};

Object_1410E25C0* sub_00000001410E25C0(Object_1410E25C0* pThis);   // 0x00000001410E25C0

struct Array_1410E2520
{
    Object_1410E25C0* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element, then frees the storage.
// 0x00000001410E2520
void sub_00000001410E2520(Array_1410E2520* pThis)
{
    if (!pThis->pData)
        return;
    unsigned int nCount = pThis->nCount;
    Object_1410E25C0* pEnd = pThis->pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        sub_00000001410E25C0(&pEnd[i]);
    if (pThis->pData)
    {
        Free_1410E2520(pThis->pData);
        pThis->pData = nullptr;
    }
}
