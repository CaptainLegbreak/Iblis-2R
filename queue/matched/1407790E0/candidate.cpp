typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060;
void sub_00000001405A5060(Shared_00000001405A5060** ppShared);   // 0x00000001405A5060
struct Slot_140779710;
void sub_0000000140779710(Slot_140779710* pSlots, void* pUnused, int nCount);   // 0x0000000140779710
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010

inline void FreeMemory_1407790E0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct SlotArray_1407790E0
{
    Slot_140779710* pData;                  // 0x00
    int nCount;                             // 0x08

    void Destroy(void* pUnused)
    {
        if (pData)
            sub_0000000140779710(pData, pUnused, nCount);
        if (pData)
        {
            FreeMemory_1407790E0(pData);
            pData = nullptr;
        }
    }
};

struct ItemArray_1407790E0
{
    Counted_140775010** pData;              // 0x00
    int nCount;                             // 0x08

    void Destroy()
    {
        if (pData)
            sub_0000000140775010(pData, 0, nCount);
        if (pData)
        {
            FreeMemory_1407790E0(pData);
            pData = nullptr;
        }
    }
};

struct Object_1407790E0
{
    char pad00[0x68];
    Shared_00000001405A5060* aShared[2];    // 0x68
    ItemArray_1407790E0 tItems;             // 0x78
    SlotArray_1407790E0 tSlots;             // 0x88
};

// Destructor body: the slot array, the counted-item array (elements released, storage freed) and the two shared
// references, in reverse order.
// 0x00000001407790E0
void sub_00000001407790E0(Object_1407790E0* pThis, void* pUnused)
{
    pThis->tSlots.Destroy(pUnused);
    pThis->tItems.Destroy();
    Shared_00000001405A5060** pp = pThis->aShared + 2;
    long long n = 2;
    do
    {
        --pp;
        sub_00000001405A5060(pp);
    } while (--n);
}
