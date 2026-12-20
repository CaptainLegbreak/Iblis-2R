#include <string.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// Copies the C string at byte offset nOffset of pSource into a fresh allocation stored at the same offset of pDest.
// Returns -1 if the destination already holds a string or the copy fails (the destination is then cleared), else 0.
// 0x00000001407DDFE0
int sub_00000001407DDFE0(const char* pSource, int nOffset, char* pDest)
{
    char** ppDest = reinterpret_cast<char**>(pDest + nOffset);
    if (!*ppDest)
    {
        const char* pText = *reinterpret_cast<char* const*>(pSource + nOffset);
        if (!pText)
            return 0;
        unsigned long long nSize = strlen(pText) + 1;
        if (nSize != 0 && nSize <= 0x80000000)
        {
            char* pCopy = static_cast<char*>(GetAllocator()->Alloc(nSize, 16));
            if (pCopy)
            {
                *ppDest = pCopy;
                strcpy(pCopy, pText);
                return 0;
            }
        }
        *ppDest = nullptr;
    }
    return -1;
}
