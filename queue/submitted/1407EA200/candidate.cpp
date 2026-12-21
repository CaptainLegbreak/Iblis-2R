typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050;
void sub_0000000140614050(Shared_0000000140614050** ppShared);   // 0x0000000140614050
struct Slot_1407EA830;
void sub_00000001407EA830(Slot_1407EA830* pSlots, void* pUnused, int nCount);   // 0x00000001407EA830
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130

inline void FreeMemory_1407EA200(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct SlotArray_1407EA200
{
    Slot_1407EA830* pData;                  // 0x00
    int nCount;                             // 0x08

    void Destroy(void* pUnused)
    {
        if (pData)
            sub_00000001407EA830(pData, pUnused, nCount);
        if (pData)
        {
            FreeMemory_1407EA200(pData);
            pData = nullptr;
        }
    }
};

struct ItemArray_1407EA200
{
    Counted_1407E6130** pData;              // 0x00
    int nCount;                             // 0x08

    void Destroy()
    {
        if (pData)
            sub_00000001407E6130(pData, 0, nCount);
        if (pData)
        {
            FreeMemory_1407EA200(pData);
            pData = nullptr;
        }
    }
};

struct Object_1407EA200
{
    char pad00[0x68];
    Shared_0000000140614050* aShared[2];    // 0x68
    ItemArray_1407EA200 tItems;             // 0x78
    SlotArray_1407EA200 tSlots;             // 0x88
};

// Destructor body: the slot array, the counted-item array (elements released, storage freed) and the two shared
// references, in reverse order.
// 0x00000001407EA200
void sub_00000001407EA200(Object_1407EA200* pThis, void* pUnused)
{
    pThis->tSlots.Destroy(pUnused);
    pThis->tItems.Destroy();
    Shared_0000000140614050** pp = pThis->aShared + 2;
    long long n = 2;
    do
    {
        --pp;
        sub_0000000140614050(pp);
    } while (--n);
}
