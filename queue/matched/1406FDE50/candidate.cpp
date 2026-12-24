struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

static inline void FreeMemory_1406FD840(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static inline void* AllocMemory_1406FD840(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct Item_1406FDE50
{
    unsigned char aBytes[16];
};

// A resizable array of 16-byte items that starts on its own 64-item buffer.
struct Array_1406FDE50
{
    Item_1406FDE50 aInline[64];             // 0x000
    Item_1406FDE50* pData;                  // 0x400
    int nCapacity;                          // 0x408
    int nSize;                              // 0x40C

    void Resize(int nNewSize);
};

// Sets the size; when it outgrows the capacity, drops the old storage (unless it is the inline buffer) and
// allocates new storage for the new size.
// 0x00000001406FDE50
void Array_1406FDE50::Resize(int nNewSize)
{
    nSize = nNewSize;
    if (nCapacity < nNewSize)
    {
        Item_1406FDE50* pOld = pData;
        nCapacity = nNewSize;
        if (pOld != aInline)
            FreeMemory_1406FD840(pOld);
        pData = static_cast<Item_1406FDE50*>(AllocMemory_1406FD840(nCapacity * 16));
    }
}
