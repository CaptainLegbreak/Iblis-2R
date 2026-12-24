typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001416CB9F0[];   // 0x00000001416CB9F0
extern void* g_00000001416CB9E0[];   // 0x00000001416CB9E0

static inline void FreeMemory_140F34660(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_140F34660
{
    void** pVtbl;                           // 0x00
    void* pBaseData;                        // 0x08
    void* pData;                            // 0x10
};

// Destructor: frees the derived buffer at 0x10, resets to the base vtable, then frees the base buffer at 0x08.
// 0x0000000140F34660
void sub_0000000140F34660(Object_140F34660* pThis)
{
    pThis->pVtbl = g_00000001416CB9F0;
    if (pThis->pData)
        FreeMemory_140F34660(pThis->pData);
    pThis->pVtbl = g_00000001416CB9E0;
    if (pThis->pBaseData)
        FreeMemory_140F34660(pThis->pBaseData);
}
