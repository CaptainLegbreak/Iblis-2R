struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14076D540)(void* pMemory);
extern FreeHook_14076D540 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_14076D540)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076D540 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_14076D540(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_14076D540(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct Item_14076DB50
{
    unsigned char aBytes[16];
};

// A resizable array of 16-byte items that starts on its own 64-item buffer.
struct Array_14076DB50
{
    Item_14076DB50 aInline[64];             // 0x000
    Item_14076DB50* pData;                  // 0x400
    int nCapacity;                          // 0x408
    int nSize;                              // 0x40C

    void Resize(int nNewSize);
};

// Sets the size; when it outgrows the capacity, drops the old storage (unless it is the inline buffer) and
// allocates new storage for the new size.
// 0x000000014076DB50
void Array_14076DB50::Resize(int nNewSize)
{
    nSize = nNewSize;
    if (nCapacity < nNewSize)
    {
        Item_14076DB50* pOld = pData;
        nCapacity = nNewSize;
        if (pOld != aInline)
            FreeMemory_14076D540(pOld);
        pData = static_cast<Item_14076DB50*>(AllocMemory_14076D540(nCapacity * 16));
    }
}
