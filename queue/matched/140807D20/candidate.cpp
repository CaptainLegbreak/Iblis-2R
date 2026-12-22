#include <stdlib.h>

struct ByteSpan_140807D20
{
    const unsigned char* pData;
    unsigned nSize;

    ByteSpan_140807D20() : pData(nullptr), nSize(0) {}
    ByteSpan_140807D20(const unsigned char* pBytes, unsigned nBytes) : pData(pBytes), nSize(nBytes) {}
};

struct ByteReader_140807D20
{
    void* pVtbl;                    // 0x00
    const unsigned char* pData;     // 0x08
    unsigned nSize;                 // 0x10
    unsigned nPos;                  // 0x14
};

// Reads a length-prefixed byte run: the top three bits of the first byte say how many more length bytes follow
// (0 to 3), the remaining bits and bytes give the big-endian length, then that many bytes are returned in place.
// False when the reader runs out of data.
// 0x0000000140807D20
bool sub_0000000140807D20(ByteReader_140807D20* pReader, ByteSpan_140807D20* pOut)
{
    *pOut = ByteSpan_140807D20();
    unsigned char aLength[4] = {};
    if (pReader->nPos + 1 > pReader->nSize)
        return false;
    const unsigned char aExtra[8] = { 0, 0, 0, 0, 1, 1, 2, 3 };
    aLength[0] = pReader->pData[pReader->nPos++];
    unsigned nExtra = aExtra[aLength[0] >> 5];
    if (nExtra)
    {
        if (pReader->nPos + nExtra > pReader->nSize)
            return false;
        for (unsigned i = 0; i < nExtra; ++i)
            aLength[1 + i] = pReader->pData[pReader->nPos + i];
        pReader->nPos += nExtra;
    }
    aLength[0] &= 0xFF >> nExtra;
    unsigned nLength = _byteswap_ulong(*reinterpret_cast<unsigned*>(aLength)) >> ((3 - nExtra) * 8);
    if (nLength)
    {
        if (pReader->nPos + nLength > pReader->nSize)
            return false;
        *pOut = ByteSpan_140807D20(pReader->pData + pReader->nPos, nLength);
        pReader->nPos += nLength;
    }
    return true;
}
