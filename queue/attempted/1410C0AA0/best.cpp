#include <atomic>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

extern const char g_0000000141756F50[];   // 0x0000000141756F50

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C0AA0
{
    const void* pVtbl;                      // 0x00
    std::atomic<int> nRefs;                 // 0x08
    int nWeaks;                             // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct Place_1410C0AA0 {};
inline void* operator new(unsigned long long, void* pWhere, Place_1410C0AA0) noexcept { return pWhere; }

inline void* Allocate(unsigned long long nSize, unsigned long long nAlign)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlign, 0) : sub_00000001407E2F70(nSize, nAlign, 0);
}

inline Block_1410C0AA0* CreateBlock(unsigned int nBytes)
{
    Block_1410C0AA0* pBlock = (Block_1410C0AA0*)Allocate(nBytes + 0x2F, 8);
    if (!pBlock)
        return nullptr;
    *(int*)&pBlock->nRefs = 0;
    pBlock->nWeaks = 0;
    pBlock->pVtbl = g_0000000141756F50;
    pBlock->nSize = nBytes;
    pBlock->pPayload = (unsigned char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    return pBlock;
}

struct Ref_1410C0AA0
{
    Block_1410C0AA0* p;

    explicit Ref_1410C0AA0(Block_1410C0AA0* pBlock) : p(pBlock)
    {
        if (p)
            ++p->nRefs;
    }
};

struct Dims_1410C0AA0
{
    unsigned int aSize[3];                  // 0x00
};

struct Buffer_1410C0AA0
{
    Block_1410C0AA0* p;
};

void sub_000000014107D8C0(const unsigned char* pSource, unsigned int nCount, unsigned char* pDest, int nFlags, unsigned int nOut);   // 0x000000014107D8C0

// Returns a new buffer of 8 bytes an element, converted from the source buffer of the given dimensions.
// 0x00000001410C0AA0
Ref_1410C0AA0 sub_00000001410C0AA0(const Buffer_1410C0AA0* pSource, const Dims_1410C0AA0* pDims)
{
    unsigned int nCount = pDims->aSize[0] * (pDims->aSize[2] * pDims->aSize[1]);
    Ref_1410C0AA0 tResult(CreateBlock(nCount * 8));
    if (tResult.p)
        sub_000000014107D8C0(pSource->p->pPayload, nCount, tResult.p->pPayload, 0, nCount * 4);
    return tResult;
}
