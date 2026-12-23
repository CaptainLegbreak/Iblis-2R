extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_14079B880)(void* pMemory);
extern FreeHook_14079B880 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_14079B880)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14079B880 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_14079B880(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_14079B880(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

// A pointer array with 16 pointers of inline storage; the data pointer points at the inline storage until it grows.
struct SmallPtrArray_14079B880
{
    void* aInline[16];                      // 0x000
    void** pData;                           // 0x080
    int nCapacity;                          // 0x088
    int nSize;                              // 0x08C

    void PushBack(void* const& pValue)
    {
        if (nSize == nCapacity)
        {
            nCapacity *= 2;
            void** pNew = (void**)AllocMemory_14079B880(nCapacity * 8);
            memcpy(pNew, pData, (long long)nSize * 8);
            if (pData != aInline)
                FreeMemory_14079B880(pData);
            pData = pNew;
        }
        pData[nSize] = pValue;
        ++nSize;
    }
};

// Appends a pointer, doubling the storage (off the inline buffer) when full.
// 0x000000014079B880
void sub_000000014079B880(SmallPtrArray_14079B880* pArray, void* const* pValue)
{
    pArray->PushBack(*pValue);
}
