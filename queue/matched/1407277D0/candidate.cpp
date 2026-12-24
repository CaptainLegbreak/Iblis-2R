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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430
extern char g_0000000141E80BB1;   // 0x0000000141E80BB1

static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

struct Element_1407277D0
{
    char aData[0x100];
};

// A vector of 256-byte elements with room for 16 in place before it moves to the heap.
struct SmallVector_1407277D0
{
    Element_1407277D0 aInline[16];          // 0x0000
    Element_1407277D0* pData;               // 0x1000
    int nCapacity;                          // 0x1008
    int nSize;                              // 0x100C

    void PushBack(const Element_1407277D0& tElement);
};

// 0x00000001407277D0
void SmallVector_1407277D0::PushBack(const Element_1407277D0& tElement)
{
    if (nSize == nCapacity)
    {
        AllocHook_1406FD840 pfnAllocHook = g_0000000141E09430;
        nCapacity *= 2;
        int nBytes = nCapacity * (int)sizeof(Element_1407277D0);
        Element_1407277D0* pNew;
        if (pfnAllocHook)
            pNew = (Element_1407277D0*)pfnAllocHook(nBytes, 16, "", 0, "");
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
            pNew = (Element_1407277D0*)pfnAlloc(pAllocator, (long long)nBytes, 16);
        }
        memcpy(pNew, pData, nSize * sizeof(Element_1407277D0));
        if (pData != aInline)
            FreeMemory(pData);
        pData = pNew;
    }
    pData[nSize] = tElement;
    ++nSize;
}
