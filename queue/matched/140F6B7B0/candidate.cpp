typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001416CCC90[];   // 0x00000001416CCC90

inline void FreeMemory_140F6B7B0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_140F6B7B0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    void* p10;                              // 0x10
    char unk0x18[0x20 - 0x18];
    void* p20;                              // 0x20
};

// Destructor: frees the buffers at +0x20 and +0x10 through the free hook and clears them.
// 0x0000000140F6B7B0
void sub_0000000140F6B7B0(Object_140F6B7B0* pThis)
{
    pThis->pVtbl = g_00000001416CCC90;
    if (pThis->p20)
    {
        FreeMemory_140F6B7B0(pThis->p20);
        pThis->p20 = 0;
    }
    if (pThis->p10)
    {
        FreeMemory_140F6B7B0(pThis->p10);
        pThis->p10 = 0;
    }
}
