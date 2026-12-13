typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees through the installed hook, or the default free when none is installed.
inline void Free_140F006C0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_140F006C0
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
};

void sub_0000000140EFF3C0(Object_140F006C0* pThis);   // 0x0000000140EFF3C0

// Destructor: releases the contents, then frees both buffers.
// 0x0000000140F006C0
void sub_0000000140F006C0(Object_140F006C0* pThis)
{
    sub_0000000140EFF3C0(pThis);
    if (pThis->pFirst)
    {
        Free_140F006C0(pThis->pFirst);
        pThis->pFirst = nullptr;
    }
    if (pThis->pSecond)
    {
        Free_140F006C0(pThis->pSecond);
        pThis->pSecond = nullptr;
    }
}
