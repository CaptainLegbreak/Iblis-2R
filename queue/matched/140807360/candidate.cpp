// Destructor body: frees the second buffer, clears the first (sub_0000000140807E40 with its size) and frees it through the
// installed free hook or the default free, then restores the base vtable.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Slot_140807E40;
void sub_0000000140807E40(Slot_140807E40* pSlots, int nFirst, int nLast);   // 0x0000000140807E40
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

inline void FreeMemory_140807360(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffers_140807360
{
    const void* pVtbl;                      // 0x00
    void* pData;                            // 0x08
    int nSize;                              // 0x10
    void* pExtra;                           // 0x18
};

// 0x0000000140807360
void sub_0000000140807360(Buffers_140807360* pObject)
{
    if (pObject->pExtra)
    {
        FreeMemory_140807360(pObject->pExtra);
        pObject->pExtra = nullptr;
    }
    if (pObject->pData)
    {
        sub_0000000140807E40((Slot_140807E40*)pObject->pData, 0, pObject->nSize);
        if (pObject->pData)
        {
            FreeMemory_140807360(pObject->pData);
            pObject->pData = nullptr;
        }
    }
    pObject->pVtbl = g_000000014173CBA8;
}
