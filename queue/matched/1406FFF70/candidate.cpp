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

static inline void FreeMemory_1406FFF70(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static inline void* AllocMemory_1406FFF70(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

// An int array with 32 ints of inline storage; the data pointer points at the inline storage until it grows.
struct SmallIntArray_1406FFF70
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
            int* pNew = (int*)AllocMemory_1406FFF70(nCapacity * 4);
            memcpy(pNew, pData, (long long)nSize * 4);
            if (pData != aInline)
                FreeMemory_1406FFF70(pData);
            pData = pNew;
        }
        pData[nSize] = nValue;
        ++nSize;
    }
};

// Appends an int, doubling the storage (off the inline buffer) when full.
// 0x00000001406FFF70
void sub_00000001406FFF70(SmallIntArray_1406FFF70* pArray, const int* pValue)
{
    pArray->PushBack(*pValue);
}
