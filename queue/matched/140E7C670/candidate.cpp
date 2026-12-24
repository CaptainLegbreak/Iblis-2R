typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees through the installed hook, or the default free when none is installed.
inline void Free_140E7C670(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_140E7C670
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
};

void sub_0000000140E7C6E0(Object_140E7C670* pThis);   // 0x0000000140E7C6E0

// Destructor: releases the contents, then frees both buffers.
// 0x0000000140E7C670
void sub_0000000140E7C670(Object_140E7C670* pThis)
{
    sub_0000000140E7C6E0(pThis);
    if (pThis->pFirst)
    {
        Free_140E7C670(pThis->pFirst);
        pThis->pFirst = nullptr;
    }
    if (pThis->pSecond)
    {
        Free_140E7C670(pThis->pSecond);
        pThis->pSecond = nullptr;
    }
}
