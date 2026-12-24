
#include <cstring>

struct Stream_140966A60;
typedef unsigned int (*ReadFn140966A60)(Stream_140966A60* pStream, unsigned int nPos, void* pDest, unsigned int nSize);

struct Stream_140966A60
{
    unsigned char* pData;                   // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nPos;                      // 0x0C
    char unk0x10[0x10];
    ReadFn140966A60 pfnRead;                // 0x20
};

// Reads up to nSize bytes at nPos, through the stream's callback when it has one; returns 0x55 when past the end or short.
// 0x0000000140966A60
int sub_0000000140966A60(Stream_140966A60* pStream, unsigned int nPos, void* pDest, unsigned int nSize)
{
    unsigned int nRead = pStream->nLength;
    if (nPos >= nRead)
        return 0x55;
    if (pStream->pfnRead)
        nRead = pStream->pfnRead(pStream, nPos, pDest, nSize);
    else
    {
        nRead -= nPos;
        if (nRead > nSize)
            nRead = nSize;
        memcpy(pDest, pStream->pData + nPos, nRead);
    }
    pStream->nPos = nRead + nPos;
    return nRead < nSize ? 0x55 : 0;
}
