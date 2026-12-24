// Destructor body: frees the second buffer, clears the first (sub_0000000140775010 with its size) and frees it through the
// installed free hook or the default free, then restores the base vtable.
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
extern const char g_000000014164FF38[];   // 0x000000014164FF38

inline void FreeMemory_1407962C0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffers_1407962C0
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    int nSize;                              // 0x10
    void* pExtra;                           // 0x18
};

// 0x00000001407962C0
void sub_00000001407962C0(Buffers_1407962C0* pObject)
{
    if (pObject->pExtra)
    {
        FreeMemory_1407962C0(pObject->pExtra);
        pObject->pExtra = nullptr;
    }
    if (pObject->pData)
    {
        sub_0000000140775010((Counted_140775010**)pObject->pData, 0, pObject->nSize);
        if (pObject->pData)
        {
            FreeMemory_1407962C0(pObject->pData);
            pObject->pData = nullptr;
        }
    }
    pObject->pVtbl = g_000000014164FF38;
}
