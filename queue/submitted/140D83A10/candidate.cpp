#include <cstring>
#include <intrin.h>

extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)

struct BitReader_140D83460
{
    unsigned int* pWords;                  // 0x00
    unsigned int nCapacity;                 // 0x08 (words)
    unsigned int nWords;                    // 0x0C (complete words in the buffer)
    unsigned int nTailBytes;                    // 0x10 (bytes in the incomplete word at the tail)
    unsigned int nConsumed;            // 0x14
    unsigned int nBitsInWord;             // 0x18 (within the word at nConsumed)
    unsigned int nReadCrc16;                // 0x1C
    unsigned int nCrc16Align;               // 0x20 (bits of the current word already in the CRC)
};

namespace n140D83460 {



typedef unsigned long long size_t;

typedef int (*ReadFn_140D83460)(void* pDest, size_t* pSize, void* pUser);

// A big-endian bit reader's word buffer.
struct BitReader_140D83460
{
    unsigned int* pWords;                   // 0x00
    unsigned int nCapacity;                 // 0x08, in words
    unsigned int nWords;                    // 0x0C, whole words held
    unsigned int nTailBytes;                // 0x10, bytes of a partial word after them
    unsigned int nConsumed;                 // 0x14, words already read
    char unk18[0x28 - 0x18];
    ReadFn_140D83460 pfnRead;               // 0x28
    void* pUser;                            // 0x30
};

// Refills the buffer: drops the words already consumed, reads more bytes through the callback after the held ones and
// byte-swaps the new words to host order. Returns 0 when there is no room or nothing could be read.
static __declspec(noinline) int sub_0000000140D83460(BitReader_140D83460* pReader)
{
    unsigned int nConsumed = pReader->nConsumed;
    if (nConsumed)
    {
        memcpy(pReader->pWords, pReader->pWords + nConsumed,
               ((pReader->nTailBytes != 0) - nConsumed + pReader->nWords) * 4);
        pReader->nWords -= nConsumed;
        pReader->nConsumed = 0;
    }
    size_t nSize = (pReader->nCapacity - pReader->nWords) * 4 - pReader->nTailBytes;
    if (!nSize)
        return 0;
    char* pDest = (char*)pReader->pWords + pReader->nWords * 4ull + pReader->nTailBytes;
    if (pReader->nTailBytes)
        pReader->pWords[pReader->nWords] = _byteswap_ulong(pReader->pWords[pReader->nWords]);
    if (!pReader->pfnRead(pDest, &nSize, pReader->pUser))
        return 0;
    unsigned int nEnd = (unsigned int)((pReader->nTailBytes + pReader->nWords * 4 + nSize + 3) >> 2);
    for (unsigned int i = pReader->nWords; i < nEnd; ++i)
        pReader->pWords[i] = _byteswap_ulong(pReader->pWords[i]);
    unsigned int nTotal = pReader->nTailBytes + pReader->nWords * 4 + (unsigned int)nSize;
    pReader->nWords = nTotal >> 2;
    pReader->nTailBytes = nTotal & 3;
    return 1;
}

typedef BitReader_140D83460* T0_;
}
static __forceinline int sub_0000000140D83460(BitReader_140D83460* a0) { return (int)n140D83460::sub_0000000140D83460((n140D83460::T0_)a0); }
namespace n140D833A0 {
// Takes the pending bits of the 32-bit word that is being written into the CRC-16 (polynomial 0x8005) of a frame.
struct BitWriter_140D833A0
{
    char _unk0x00[0x1C];
    unsigned int nCrc16;                    // 0x1C
    int nCrc16Align;                        // 0x20  bits of the word that the CRC has already
};

// The table of the CRC-16 with polynomial 0x8005, most significant bit first.
struct Crc16Table_140D833A0
{
    unsigned int an[256];

    constexpr Crc16Table_140D833A0() : an()
    {
        for (unsigned int i = 0; i < 256; ++i)
        {
            unsigned int n = i << 8;
            for (int nBit = 0; nBit < 8; ++nBit)
                n = ((n << 1) ^ ((n & 0x8000) != 0 ? 0x8005 : 0)) & 0xFFFF;
            an[i] = n;
        }
    }
};
static constexpr Crc16Table_140D833A0 g_tCrc16Table;

#define CRC16_UPDATE(n, nCrc) ((((nCrc) << 8) & 0xFFFF) ^ g_tCrc16Table.an[((nCrc) >> 8) ^ (n)])

static __declspec(noinline) void sub_0000000140D833A0(BitWriter_140D833A0* pWriter, unsigned int nWord)
{
    unsigned int nCrc = pWriter->nCrc16;
    switch (pWriter->nCrc16Align)
    {
    case 0: nCrc = CRC16_UPDATE(nWord >> 24, nCrc);
    case 8: nCrc = CRC16_UPDATE((nWord >> 16) & 0xFF, nCrc);
    case 16: nCrc = CRC16_UPDATE((nWord >> 8) & 0xFF, nCrc);
    case 24: pWriter->nCrc16 = CRC16_UPDATE(nWord & 0xFF, nCrc);
    }
    pWriter->nCrc16Align = 0;
}

typedef BitWriter_140D833A0* T0_;
typedef unsigned int T1_;
}
static __forceinline void sub_0000000140D833A0(BitReader_140D83460* a0, unsigned int a1) { n140D833A0::sub_0000000140D833A0((n140D833A0::T0_)a0, (n140D833A0::T1_)a1); }
inline unsigned int CountLeadingZeros(unsigned int nValue)
{
    unsigned long nIndex;
    _BitScanReverse(&nIndex, nValue);
    return nIndex ^ 31U;
}

// Counts the zero bits up to the next set bit (FLAC's unary code) and moves past both; false when the client runs dry.
// __restrict, allowed with proof (owner, 2026-12-30). pValue never overlaps the reader or its word buffer: the function
// has three calls and its address is taken nowhere. 0x140D81F70 (+70) and 0x140D83B50 (+4B, +1F9) each pass the address
// of an unsigned int of their own stack frame, while the reader is the decoder's own object (loaded from the decoder at
// 0x140D81F70, a parameter at 0x140D83B50) and pWords is the buffer that the reader allocated, so neither can be that local.
// 0x0000000140D83A10
int sub_0000000140D83A10(BitReader_140D83460* pReader, unsigned int* __restrict pValue)
{
    unsigned int i;
    *pValue = 0;
    while (1)
    {
        while (pReader->nConsumed < pReader->nWords)
        {
            const unsigned int nBits = pReader->pWords[pReader->nConsumed] << pReader->nBitsInWord;
            if (nBits)
            {
                i = CountLeadingZeros(nBits);
                *pValue += i;
                i++;
                pReader->nBitsInWord += i;
                if (pReader->nBitsInWord >= 32)
                {
                    sub_0000000140D833A0(pReader, pReader->pWords[pReader->nConsumed]);
                    pReader->nConsumed++;
                    pReader->nBitsInWord = 0;
                }
                return 1;
            }
            else
            {
                *pValue += 32 - pReader->nBitsInWord;
                sub_0000000140D833A0(pReader, pReader->pWords[pReader->nConsumed]);
                pReader->nConsumed++;
                pReader->nBitsInWord = 0;
            }
        }
        // The bytes of a last, incomplete word.
        if (pReader->nTailBytes * 8 > pReader->nBitsInWord)
        {
            const unsigned int nEnd = pReader->nTailBytes * 8;
            const unsigned int nBits = (pReader->pWords[pReader->nConsumed] & (0xFFFFFFFFu << (32 - nEnd))) << pReader->nBitsInWord;
            if (nBits)
            {
                i = CountLeadingZeros(nBits);
                *pValue += i;
                i++;
                pReader->nBitsInWord += i;
                return 1;
            }
            else
            {
                *pValue += nEnd - pReader->nBitsInWord;
                pReader->nBitsInWord = nEnd;
            }
        }
        if (!sub_0000000140D83460(pReader))
            return 0;
    }
}
