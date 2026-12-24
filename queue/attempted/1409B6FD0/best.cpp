#include <intrin.h>
#include <malloc.h>
#include <string.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern volatile long g_0000000141C1DD88;   // 0x0000000141C1DD88

struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

// One element of a layout description; its name is copied into the layout's own block
struct Element_1409B6FD0
{
    char pad00[0x10];
    const char* szName;                 // 0x10
    char pad18[0x20 - 0x18];
};

struct LayoutDesc_1409B6FD0
{
    unsigned long long nUnknown00;      // 0x00
    unsigned int nElements;             // 0x08
    Element_1409B6FD0* pElements;       // 0x10
};

// One allocation: the header, the elements, then their names
struct Layout_1409B6FD0
{
    int nId;                            // 0x00
    LayoutDesc_1409B6FD0* pDesc;        // 0x08
    LayoutDesc_1409B6FD0 tDesc;         // 0x10
};

struct Device_1409B6FD0
{
    char pad00[0x10];
    IAllocator_415AEB00* pAllocator;    // 0x10

    Error_1409D5910 CreateLayout(const LayoutDesc_1409B6FD0* pDesc, Layout_1409B6FD0** ppLayout);
};

// Copies at most nCapacity - 1 characters and ends the copy
static inline void CopyString_1409B6FD0(char* szDest, unsigned long long nCapacity, const char* szSource)
{
    const unsigned long long nLength = strlen(szSource);
    if (nCapacity)
    {
        unsigned long long nCopy = nCapacity - 1;
        if (nLength < nCopy)
            nCopy = nLength;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
}

// Makes a layout in one block with the next id: a copy of the description, its elements, and their names.
// 0x00000001409B6FD0
Error_1409D5910 Device_1409B6FD0::CreateLayout(const LayoutDesc_1409B6FD0* pDesc, Layout_1409B6FD0** ppLayout)
{
    const unsigned int nElements = pDesc->nElements;
    IAllocator_415AEB00* pBlockAllocator = pAllocator;
    unsigned long long nSize = sizeof(Layout_1409B6FD0) + (unsigned long long)nElements * sizeof(Element_1409B6FD0);
    unsigned long long* pNameOffsets = (unsigned long long*)_alloca((unsigned long long)nElements * sizeof(unsigned long long));
    for (unsigned int i = 0; i < pDesc->nElements; ++i)
    {
        if (const char* szName = pDesc->pElements[i].szName)
        {
            pNameOffsets[i] = nSize;
            nSize += strlen(szName) + 1;
        }
    }

    Layout_1409B6FD0* pLayout = (Layout_1409B6FD0*)pBlockAllocator->Allocate(nSize, 0x10);
    pLayout->nId = 0;
    pLayout->pDesc = nullptr;
    pLayout->nId = _InterlockedIncrement(&g_0000000141C1DD88);
    Element_1409B6FD0* pElements = (Element_1409B6FD0*)(pLayout + 1);
    for (unsigned long long i = 0; i < pDesc->nElements; ++i)
        pElements[i] = pDesc->pElements[i];
    pLayout->tDesc = *pDesc;
    pLayout->pDesc = &pLayout->tDesc;
    pLayout->tDesc.pElements = pElements;
    for (unsigned int i = 0; i < pDesc->nElements; ++i)
    {
        if (const char* szName = pDesc->pElements[i].szName)
        {
            char* szCopy = (char*)pLayout + pNameOffsets[i];
            CopyString_1409B6FD0(szCopy, nSize - pNameOffsets[i], szName);
            pElements[i].szName = szCopy;
        }
    }
    *ppLayout = pLayout;
    return Error_1409D5910(0);
}
