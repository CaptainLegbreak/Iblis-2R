extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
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

template <class T>
inline const T& Max_14076E2A0(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

// A growable array of ints that starts on its own 256-entry buffer.
struct IntArray_14076E2A0
{
    int* pData;                 // 0x000
    int aInline[256];           // 0x008
    int nSize;                  // 0x408
    int nCapacity;              // 0x40C

    void PushBack(const int& nValue);
};

// Appends a value, growing the storage by half (at least to 2) when it is full.
// 0x000000014076E2A0
void IntArray_14076E2A0::PushBack(const int& nValue)
{
    if (nSize == nCapacity)
    {
        int* pOld = pData;
        int nNewCapacity = Max_14076E2A0(nCapacity + (nCapacity >> 1), 2);
        AllocHook_14076D540 pfnAllocHook = g_0000000141EF8698;
        nCapacity = nNewCapacity;
        int nBytes = nNewCapacity * 4;
        int* pNew;
        if (pfnAllocHook)
            pNew = static_cast<int*>(pfnAllocHook(nBytes, 16, g_00000001415F6C40, 0, g_00000001415F6C40));
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
            pNew = static_cast<int*>(pfnAlloc(pAllocator, (long long)nBytes, 16));
        }
        pData = pNew;
        memcpy(pData, pOld, nSize * sizeof(int));
        if (pOld != aInline)
            FreeMemory_14076D540(pOld);
    }
    pData[nSize] = nValue;
    ++nSize;
}
