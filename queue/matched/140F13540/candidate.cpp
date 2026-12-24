typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140F13540(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Holder_140F12EE0
{
    char pad00[0x18];                         // the counted holder that 0x140F12EE0 destroys
};

void sub_0000000140F12EE0(Holder_140F12EE0* pElement);   // 0x0000000140F12EE0

struct Array_140F13540
{
    Holder_140F12EE0* pData;     // 0x00
    unsigned int nCount;        // 0x08
};

// Destroys every element, then frees the storage.
// 0x0000000140F13540
void sub_0000000140F13540(Array_140F13540* pThis)
{
    if (!pThis->pData)
        return;
    unsigned int nCount = pThis->nCount;
    Holder_140F12EE0* pEnd = pThis->pData + nCount;
    for (int i = -(int)nCount; i < 0; ++i)
        sub_0000000140F12EE0(&pEnd[i]);
    if (pThis->pData)
    {
        Free_140F13540(pThis->pData);
        pThis->pData = nullptr;
    }
}
