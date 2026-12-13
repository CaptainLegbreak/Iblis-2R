typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001417BA268[];   // 0x00000001417BA268

inline void FreeMemory_140FEFA80(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_140FEFA80
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    void* p10;                              // 0x10
    char unk0x18[0x20 - 0x18];
    void* p20;                              // 0x20
};

// Destructor: frees the buffers at +0x20 and +0x10 through the free hook and clears them.
// 0x0000000140FEFA80
void sub_0000000140FEFA80(Object_140FEFA80* pThis)
{
    pThis->pVtbl = g_00000001417BA268;
    if (pThis->p20)
    {
        FreeMemory_140FEFA80(pThis->p20);
        pThis->p20 = 0;
    }
    if (pThis->p10)
    {
        FreeMemory_140FEFA80(pThis->p10);
        pThis->p10 = 0;
    }
}
