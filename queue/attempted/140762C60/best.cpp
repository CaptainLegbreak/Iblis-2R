// Appends one 4-byte item, growing the storage by half (at least 2 items) when it is full.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void (*FreeHook_140762C60)(void* pMemory);
extern FreeHook_140762C60 g_0000000141EF86A0;   // 0x0000000141EF86A0
typedef void* (*AllocHook_140762C60)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_140762C60 g_0000000141EF8698;   // 0x0000000141EF8698
// iblis: differs the hook takes the size as an int here (retail passes it in ecx, not a sign-extended rcx)
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

static inline void FreeMemory_140762C60(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

static inline void* AllocMemory_140762C60(int nSize)
{
    if (g_0000000141EF8698)
        return g_0000000141EF8698(nSize, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
    return sub_0000000140BB4BD0()->Allocate((long long)nSize, 16);
}

struct IntArray_140762C60
{
    int* pData;                             // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C
};

// 0x0000000140762C60
void sub_0000000140762C60(IntArray_140762C60* pThis, const int* pValue)
{
    if (pThis->nSize == pThis->nCapacity)
    {
        int nNew = 2;
        int nGrow = pThis->nCapacity + (pThis->nCapacity >> 1);
        if (nGrow > nNew)
            nNew = nGrow;
        pThis->nCapacity = nNew;
        int* pNew = (int*)AllocMemory_140762C60(nNew * (int)sizeof(int));
        memcpy(pNew, pThis->pData, pThis->nSize * sizeof(int));
        FreeMemory_140762C60(pThis->pData);
        pThis->pData = pNew;
    }
    pThis->pData[pThis->nSize] = *pValue;
    ++pThis->nSize;
}
