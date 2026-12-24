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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

// Copies the C string at byte offset nOffset of pSource into a fresh allocation stored at the same offset of pDest.
// Returns -1 if the destination already holds a string or the copy fails (the destination is then cleared), else 0.
// 0x000000014076CEC0
int sub_000000014076CEC0(const char* pSource, int nOffset, char* pDest)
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
