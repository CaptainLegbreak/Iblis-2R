extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
extern const char g_0000000141756F50[];   // 0x0000000141756F50

// A reference-counted block with its payload stored inline after the header, aligned to 16 bytes.
struct Block_1410C0580
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    unsigned char* pPayload;                // 0x10
    unsigned int nSize;                     // 0x18
};

struct Ref_1410C0580
{
    Block_1410C0580* pBlock;
};

struct Size_1410C19A0
{
    unsigned int aSize[3];                  // 0x00: width, height, depth

    __forceinline unsigned int Product() const
    {
        unsigned int nProduct = aSize[0];
        for (int i = 1; i < 3; ++i)
            nProduct *= aSize[i];
        return nProduct;
    }
};

// Expands pixels of four bits a channel to four bytes each, in a new block (a null reference when the allocation fails).
// 0x00000001410C19A0
Ref_1410C0580* sub_00000001410C19A0(Ref_1410C0580* pResult, const Ref_1410C0580* pFrom, const Size_1410C19A0* pSize)
{
    const unsigned int nSize = pSize->Product() * 4;
    const unsigned int nBytes = nSize + 0x2F;
    Block_1410C0580* pBlock;
    if (g_0000000141DE7268)
        pBlock = (Block_1410C0580*)g_0000000141DE7268(nBytes, 8, 0);
    else
        pBlock = (Block_1410C0580*)sub_00000001407E2F70(nBytes, 8, 0);
    if (!pBlock)
    {
        pResult->pBlock = nullptr;
        return pResult;
    }
    pBlock->nUses = 0;
    pBlock->nWeaks = 0;
    pBlock->nSize = nSize;
    pBlock->pVtbl = g_0000000141756F50;
    pBlock->pPayload = (unsigned char*)(((unsigned long long)pBlock + 0x2F) & ~0xFull);
    _InterlockedIncrement(&pBlock->nUses);
    const unsigned char* pSource = pFrom->pBlock->pPayload;
    unsigned char* pDest = pBlock->pPayload;
    const unsigned char* pEnd = pDest + nSize;
    while (pDest < pEnd)
    {
        const unsigned char nFirst = pSource[0];
        const unsigned char nSecond = pSource[1];
        pSource += 2;
        const unsigned char nR = nFirst & 0xF;
        const unsigned char nG = nFirst >> 4;
        const unsigned char nB = nSecond & 0xF;
        const unsigned char nA = nSecond >> 4;
        pDest[0] = (nR << 4) | nR;
        pDest[1] = (nG << 4) | nG;
        pDest[2] = (nB << 4) | nB;
        pDest[3] = (nA << 4) | nA;
        pDest += 4;
    }
    pResult->pBlock = pBlock;
    return pResult;
}
