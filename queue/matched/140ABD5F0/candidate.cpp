void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
namespace Known_140B4BD10
{
extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140B4BD10
static __declspec(noinline) long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001415C32E8[pSource[i] >> 4];
            *pOut++ = g_00000001415C32E8[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}
}
using Known_140B4BD10::sub_0000000140B4BD10;

struct Key_140ABD5F0
{
    unsigned char aBytes[16];
};

struct Span_140ABD5F0
{
    unsigned int nOffset;
    unsigned int nSize;
};

struct EncodedBlock_140ABD5F0
{
    unsigned int nDecodedSize;          // 0x00
    unsigned int nEncodedSize;          // 0x04
    char pad_0008[0x10];
};

struct EncodedHeader_140ABD5F0
{
    char pad_0000[0x10];
    EncodedBlock_140ABD5F0* pBlocks;    // 0x10
    unsigned int nBlocks;               // 0x18

    // Finds the encoded bytes that hold a span of the decoded file, and the decoded span they give.
    bool Find(const Span_140ABD5F0& tSpan, Span_140ABD5F0& tEncoded, Span_140ABD5F0* pDecoded) const
    {
        Span_140ABD5F0 tUnused = {};
        Span_140ABD5F0& tDecoded = pDecoded ? *pDecoded : tUnused;
        tEncoded = Span_140ABD5F0();
        if (!this)
            return false;
        if (tSpan.nSize == 0)
            return true;
        const unsigned int nEnd = tSpan.nOffset + tSpan.nSize;
        bool bFound = false;
        unsigned int nDecoded = 0;
        unsigned int nEncoded = 0;
        for (unsigned int i = 0; i < nBlocks; ++i)
        {
            const EncodedBlock_140ABD5F0& tBlock = pBlocks[i];
            if (!bFound && nDecoded + tBlock.nDecodedSize > tSpan.nOffset)
            {
                    tEncoded.nOffset = nEncoded;
                    bFound = true;
                    tDecoded.nOffset = nDecoded;
            }
            if (bFound)
            {
                if (nDecoded + tBlock.nDecodedSize >= nEnd)
                {
                    tEncoded.nSize = nEncoded + tBlock.nEncodedSize - tEncoded.nOffset;
                    tDecoded.nSize = nDecoded + tBlock.nDecodedSize - tDecoded.nOffset;
                    tEncoded.nOffset += nBlocks * sizeof(EncodedBlock_140ABD5F0) + 12;
                    return true;
                }
            }
            nEncoded += tBlock.nEncodedSize;
            nDecoded += tBlock.nDecodedSize;
        }
        return false;
    }
};

struct EncodedFile_140ABD5F0
{
    char pad_0000[0x20];
    EncodedHeader_140ABD5F0* pHeader;   // 0x20
};

struct Tact_140ABD5F0
{
    char pad_0000[0x890];
    char tHeap[1];                      // 0x890
};

struct ReadOp_140ABD5F0
{
    char pad_0000[0x10];
    Tact_140ABD5F0* pTact;              // 0x10
    char pad_0018[0x40];
    Key_140ABD5F0 tKey;                 // 0x58
    char pad_0068[4];
    Key_140ABD5F0 tEncodedKey;          // 0x6C
    char pad_007C[0x1C];
    char* pDest;                        // 0x98
    char pad_00A0[4];
    Span_140ABD5F0 tSpan;               // 0xA4
    char pad_00AC[0x1C];
    unsigned int nBuffer;               // 0xC8
    char pad_00CC[4];
    char* pBuffer;                      // 0xD0
    EncodedFile_140ABD5F0* pFile;       // 0xD8
    char pad_00E0[4];
    Span_140ABD5F0 tEncoded;            // 0xE4
    Span_140ABD5F0 tDecoded;            // 0xEC
};
void sub_0000000140ABD510(ReadOp_140ABD5F0* pThis);   // 0x0000000140ABD510
// iblis: differs the same object, seen through the types this unit names
void* sub_0000000140AB84A0(void* pHeap, unsigned int nSize);   // 0x0000000140AB84A0

// Works out which encoded bytes a read needs, and where they are decoded to.
// 0x0000000140ABD5F0
unsigned char sub_0000000140ABD5F0(ReadOp_140ABD5F0* pThis)
{
    sub_0000000140ABD510(pThis);
    if (!pThis->pFile->pHeader->Find(pThis->tSpan, pThis->tEncoded, &pThis->tDecoded))
    {
        char szKey[0x21];
        char szEncodedKey[0x21];
// iblis: differs the same object, seen through the types this unit names
        sub_0000000140B4BD10(szKey, sizeof(szKey), pThis->tKey.aBytes, 16);
// iblis: differs the same object, seen through the types this unit names
        sub_0000000140B4BD10(szEncodedKey, sizeof(szEncodedKey), pThis->tEncodedKey.aBytes, 16);
        sub_0000000140B57020("tact", 4, "<>", 0, "Invalid C-Span (%u, %u) requested for file %s|%s.", pThis->tSpan.nOffset, pThis->tSpan.nSize, szKey, szEncodedKey);
        return 3;
    }
    pThis->nBuffer = pThis->tDecoded.nSize;
    if (pThis->nBuffer == pThis->tSpan.nSize)
        pThis->pBuffer = pThis->pDest;
    else
        pThis->pBuffer = (char*)sub_0000000140AB84A0(pThis->pTact->tHeap, pThis->nBuffer);
    return 0;
}
