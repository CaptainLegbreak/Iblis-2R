#include <string.h>

struct Info_140B9A690
{
    long long n0;
    long long n8;
};

struct Stream_140B9A690
{
    char ab0000[8];
    long long nRemaining;           // 0x008
    const unsigned char* pCursor;   // 0x010
    char ab0018[0x1E0 - 0x18];
    Info_140B9A690 tNextInfo;       // 0x1E0
    const unsigned char* pNext;     // 0x1F0
    long long nNextSize;            // 0x1F8
    int nBuffer;                    // 0x200
};

struct Source_140B9A690
{
    char ab0000[0x1B8];
    Stream_140B9A690* pStream;      // 0x1B8
    char ab01C0[0x10];
    bool bFirstBuffer;              // 0x1D0
    char ab01D1[0x1180 - 0x1D1];
    Info_140B9A690 tInfo;           // 0x1180
};

// fread-style read callback over two chained memory buffers: copies what is asked from the current
// buffer, and once it runs out moves on to the queued next buffer.
// 0x0000000140B9A690
size_t sub_0000000140B9A690(void* pDest, size_t nSize, size_t nCount, Source_140B9A690* pSource)
{
    Stream_140B9A690* pStream = pSource->pStream;
    long long nBytes = nSize * nCount;
    if (!pStream->nRemaining)
        return 0;
    pSource->bFirstBuffer = pStream->nBuffer == 1;
    if (pStream->nRemaining <= nBytes)
    {
        memcpy(pDest, pStream->pCursor, pStream->nRemaining);
        long long nRead = pStream->nRemaining;
        if (pStream->nNextSize)
        {
            pStream->pCursor = pStream->pNext;
            pStream->nRemaining = pStream->nNextSize;
            pSource->tInfo.n0 = pStream->tNextInfo.n0;
            pSource->tInfo.n8 = pStream->tNextInfo.n8;
            ++pStream->nBuffer;
            pStream->nNextSize = 0;
        }
        else
            pStream->nRemaining = 0;
        return nRead;
    }
    memcpy(pDest, pStream->pCursor, nBytes);
    pStream->pCursor += nBytes;
    pStream->nRemaining -= nBytes;
    return nBytes;
}
