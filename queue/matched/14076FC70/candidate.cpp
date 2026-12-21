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

typedef void (*FreeHook_14076FC70)(void* pMemory);
extern FreeHook_14076FC70 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_14076FC70)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_14076FC70 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

static inline void FreeMemory_14076FC70(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_14076FC70(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

// An int array with 32 ints of inline storage; the data pointer points at the inline storage until it grows.
struct SmallIntArray_14076FC70
{
    int aInline[32];                        // 0x00
    int* pData;                             // 0x80
    int nCapacity;                          // 0x88
    int nSize;                              // 0x8C

    void PushBack(const int& nValue)
    {
        if (nSize == nCapacity)
        {
            nCapacity *= 2;
            int* pNew = (int*)AllocMemory_14076FC70(nCapacity * 4);
            memcpy(pNew, pData, (long long)nSize * 4);
            if (pData != aInline)
                FreeMemory_14076FC70(pData);
            pData = pNew;
        }
        pData[nSize] = nValue;
        ++nSize;
    }
};

// Appends an int, doubling the storage (off the inline buffer) when full.
// 0x000000014076FC70
void sub_000000014076FC70(SmallIntArray_14076FC70* pArray, const int* pValue)
{
    pArray->PushBack(*pValue);
}
