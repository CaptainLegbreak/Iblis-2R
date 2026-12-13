typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001417B8A40[];   // 0x00000001417B8A40
extern void* g_00000001417B8FC0[];   // 0x00000001417B8FC0

static inline void FreeMemory_140FB8930(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_140FB8930
{
    void** pVtbl;                           // 0x00
    void* pBaseData;                        // 0x08
    void* pData;                            // 0x10
};

// Destructor: frees the derived buffer at 0x10, resets to the base vtable, then frees the base buffer at 0x08.
// 0x0000000140FB8930
void sub_0000000140FB8930(Object_140FB8930* pThis)
{
    pThis->pVtbl = g_00000001417B8A40;
    if (pThis->pData)
        FreeMemory_140FB8930(pThis->pData);
    pThis->pVtbl = g_00000001417B8FC0;
    if (pThis->pBaseData)
        FreeMemory_140FB8930(pThis->pBaseData);
}
