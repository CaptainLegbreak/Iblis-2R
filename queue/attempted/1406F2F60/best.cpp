// Appends one 4-byte item, growing the storage by half (at least 2 items) when it is full.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406F2F60)(void* pMemory);
extern FreeHook_1406F2F60 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406F2F60)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406F2F60 g_0000000141E09430;   // 0x0000000141E09430
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_0000000141568C30[];   // 0x0000000141568C30
extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

static inline void FreeMemory_1406F2F60(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static inline void* AllocMemory_1406F2F60(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, g_0000000141568C30, 0, g_0000000141568C30);
    return sub_0000000140B3AC60()->Allocate((long long)nSize, 16);
}

struct IntArray_1406F2F60
{
    int* pData;                             // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C
};

// 0x00000001406F2F60
void sub_00000001406F2F60(IntArray_1406F2F60* pThis, const int* pValue)
{
    if (pThis->nSize == pThis->nCapacity)
    {
        int nNew = 2;
        int nGrow = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nGrow > nNew)
            nNew = nGrow;
        pThis->nCapacity = nNew;
        int* pNew = (int*)AllocMemory_1406F2F60(nNew * (int)sizeof(int));
        memcpy(pNew, pThis->pData, pThis->nSize * sizeof(int));
        FreeMemory_1406F2F60(pThis->pData);
        pThis->pData = pNew;
    }
    pThis->pData[pThis->nSize] = *pValue;
    ++pThis->nSize;
}
