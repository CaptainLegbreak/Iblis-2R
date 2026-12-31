struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430
typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438

typedef void* (__thiscall *AllocateFunction_1405D8C50)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static inline void* AllocMemory(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* const pAllocator = sub_0000000140B3AC60();
    const AllocateFunction_1405D8C50 pfnAllocate = (*(AllocateFunction_1405D8C50**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}
struct Item_1405D8FA0;

// An array of owned items.
struct ItemArray_1405D8FA0
{
    virtual ~ItemArray_1405D8FA0();         
    Item_1405D8FA0** ppItems;               // 0x08
    int nCapacity;                          // 0x10
    int nCount;                             // 0x14

    // The old items aren't kept.
    void SetCount(int n)
    {
        nCount = n;
        if (nCapacity < n)
        {
            Item_1405D8FA0** const ppOld = ppItems;
            const FreeHook_1406FD790 pfnFree = g_0000000141E09438;
            nCapacity = n;
            if (pfnFree)
                pfnFree(ppOld);
            else
                sub_0000000140B3AC60()->Free(ppOld);
            ppItems = (Item_1405D8FA0**)AllocMemory(nCapacity * (int)sizeof(Item_1405D8FA0*));
        }
    }
};

// Makes the array hold 64 empty places.
// 0x00000001405D8C50
void sub_00000001405D8C50(ItemArray_1405D8FA0* pThis)
{
    pThis->SetCount(64);
    // non-original: this empty loop leaves no code. It settles that the 64 stores start on an aligned address; about 70
    // ordinary spellings of the loop below miss that padding or its jump targets.
    for (int nOnce = 1; nOnce; --nOnce) {}
    int i = 0;
    do
        pThis->ppItems[i] = nullptr;
    while (++i < 64);
}
