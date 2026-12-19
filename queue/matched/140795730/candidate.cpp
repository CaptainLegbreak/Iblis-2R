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
extern char g_0000000141F6FE58;   // 0x0000000141F6FE58

static inline void FreeMemory(void* pMemory)
{
    if (g_0000000141EF86A0)
        g_0000000141EF86A0(pMemory);
    else
        sub_0000000140BB4BD0()->Free(pMemory);
}

struct Element_140795730
{
    char aData[0x100];
};

// A vector of 256-byte elements with room for 16 in place before it moves to the heap.
struct SmallVector_140795730
{
    Element_140795730 aInline[16];          // 0x0000
    Element_140795730* pData;               // 0x1000
    int nCapacity;                          // 0x1008
    int nSize;                              // 0x100C

    void PushBack(const Element_140795730& tElement);
};

// 0x0000000140795730
void SmallVector_140795730::PushBack(const Element_140795730& tElement)
{
    if (nSize == nCapacity)
    {
        AllocHook_14076D540 pfnAllocHook = g_0000000141EF8698;
        nCapacity *= 2;
        int nBytes = nCapacity * (int)sizeof(Element_140795730);
        Element_140795730* pNew;
        if (pfnAllocHook)
            pNew = (Element_140795730*)pfnAllocHook(nBytes, 16, g_00000001415F6C40, 0, g_00000001415F6C40);
        else
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
            pNew = (Element_140795730*)pfnAlloc(pAllocator, (long long)nBytes, 16);
        }
        memcpy(pNew, pData, nSize * sizeof(Element_140795730));
        if (pData != aInline)
            FreeMemory(pData);
        pData = pNew;
    }
    pData[nSize] = tElement;
    ++nSize;
}
