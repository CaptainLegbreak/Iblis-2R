// Destructor body: frees the second buffer, clears the first (sub_00000001407E6130 with its size) and frees it through the
// installed free hook or the default free, then restores the base vtable.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

inline void FreeMemory_1408073E0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffers_1408073E0
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    int nSize;                              // 0x10
    void* pExtra;                           // 0x18
};

// 0x00000001408073E0
void sub_00000001408073E0(Buffers_1408073E0* pObject)
{
    if (pObject->pExtra)
    {
        FreeMemory_1408073E0(pObject->pExtra);
        pObject->pExtra = nullptr;
    }
    if (pObject->pData)
    {
        sub_00000001407E6130((Counted_1407E6130**)pObject->pData, 0, pObject->nSize);
        if (pObject->pData)
        {
            FreeMemory_1408073E0(pObject->pData);
            pObject->pData = nullptr;
        }
    }
    pObject->pVtbl = g_000000014173CBA8;
}
