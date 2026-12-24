typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F13400(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_140F12700
{
    ~Object_140F12700();   // 0x0000000140F12700
    char pad00[0xB0];
};


struct Array_140F13400
{
    Object_140F12700* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element, then frees the storage.
// 0x0000000140F13400
void sub_0000000140F13400(Array_140F13400* pThis)
{
    if (!pThis->pData)
        return;
    unsigned int nCount = pThis->nCount;
    Object_140F12700* pEnd = pThis->pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        (&pEnd[i])->~Object_140F12700();
    if (pThis->pData)
    {
        Free_140F13400(pThis->pData);
        pThis->pData = nullptr;
    }
}
