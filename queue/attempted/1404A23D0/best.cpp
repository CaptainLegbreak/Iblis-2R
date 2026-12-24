#include "D2Assert.h"

// A run of bytes taken from a receive buffer: where it starts, where it ends, and whether one was there.
struct Block_1404A23D0
{
    const unsigned char* pBegin;    // 0x00
    const unsigned char* pEnd;      // 0x08
    bool bValid;                    // 0x10
};

struct Session_1404A23D0
{
    char unk00[0x14];
    int nState;                     // 0x14
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    char unk28[0x10310 - 0x28];
    unsigned char* pBuffer;         // 0x10310
    unsigned long long nSize;       // 0x10318

    bool IsOpen() const
    {
        if (nState == 1)
            return true;
        if (nState == 3)
            return p18 != nullptr;
        return nState == 2 && p20 != nullptr;
    }

    Block_1404A23D0 ReadBlock(unsigned long long* pOffset);
};

// Takes the next block, a 16-bit length and that many bytes, from the buffer at *pOffset and moves *pOffset past it.
// Once every byte has been taken the buffer is emptied and no block comes back; a closed session gives none either.
// 0x00000001404A23D0
Block_1404A23D0 Session_1404A23D0::ReadBlock(unsigned long long* pOffset)
{
    Block_1404A23D0 tBlock;
    if (IsOpen())
    {
        unsigned long long nTotal = nSize;
        unsigned long long nOffset = *pOffset;
        if (nTotal == nOffset)
        {
            nSize = 0;
            *pOffset = 0;
            tBlock.bValid = false;
            return tBlock;
        }
        D2_ASSERT(nSize > nOffset && nSize - nOffset > 2);
        unsigned long long nLeft = nSize - nOffset - 2;
        const unsigned char* pData = pBuffer + nOffset;
        unsigned long long nLength = *(const unsigned short*)pData;
        D2_ASSERT(nLeft >= nLength);
        pData += 2;
        *pOffset = nOffset + 2 + nLength;
        tBlock.bValid = true;
        tBlock.pBegin = pData;
        tBlock.pEnd = pData + nLength;
        return tBlock;
    }
    tBlock.bValid = false;
    return tBlock;
}
