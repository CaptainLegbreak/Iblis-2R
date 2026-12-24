// 0x0000000140B74770  reads nSize bytes from a buffered stream: serves what the buffer holds and, when a
// refill callback exists and the buffer is short, reads the rest through it.

#include <cstring>

#pragma function(memcpy)

typedef int (*ReadFn_140B74770)(void* pContext, void* pDest, int nSize);

struct Stream_140B74770
{
    char pad0x00[0x10];
    ReadFn_140B74770 pfnRead;       // 0x10
    char pad0x18[0x10];
    void* pContext;                 // 0x28
    char pad0x30[0x88];
    char* pCursor;                  // 0xB8
    char* pEnd;                     // 0xC0
};

// 0x0000000140B74770
int sub_0000000140B74770(Stream_140B74770* pStream, char* pDest, int nSize)
{
    if (pStream->pfnRead != nullptr)
    {
        int nAvailable = (int)(long long)pStream->pEnd - (int)(long long)pStream->pCursor;
        if (nAvailable < nSize)
        {
            memcpy(pDest, pStream->pCursor, nAvailable);
            int nRest = nSize - nAvailable;
            ReadFn_140B74770 pfnRead = pStream->pfnRead;
            int nResult = pfnRead(pStream->pContext, pDest + nAvailable, nRest) == nRest;
            pStream->pCursor = pStream->pEnd;
            return nResult;
        }
    }
    if (pStream->pCursor + nSize <= pStream->pEnd)
    {
        memcpy(pDest, pStream->pCursor, nSize);
        pStream->pCursor += nSize;
        return 1;
    }
    return 0;
}
