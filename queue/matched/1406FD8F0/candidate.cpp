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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

static inline void FreeMemory_1406FD8F0(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static inline void* AllocMemory_1406FD8F0(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

// A pointer array with 32 pointers of inline storage; the data pointer points at the inline storage until it grows.
struct SmallPtrArray_1406FD8F0
{
    void* aInline[32];                      // 0x000
    void** pData;                           // 0x100
    int nCapacity;                          // 0x108
    int nSize;                              // 0x10C

    void PushBack(void* const& pValue)
    {
        if (nSize == nCapacity)
        {
            nCapacity *= 2;
            void** pNew = (void**)AllocMemory_1406FD8F0(nCapacity * 8);
            memcpy(pNew, pData, (long long)nSize * 8);
            if (pData != aInline)
                FreeMemory_1406FD8F0(pData);
            pData = pNew;
        }
        pData[nSize] = pValue;
        ++nSize;
    }
};

// Appends a pointer, doubling the storage (off the inline buffer) when full.
// 0x00000001406FD8F0
void sub_00000001406FD8F0(SmallPtrArray_1406FD8F0* pArray, void* const* pValue)
{
    pArray->PushBack(*pValue);
}
