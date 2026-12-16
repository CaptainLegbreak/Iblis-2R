// Reads up to nBytes from a memory stream at its position: copies what is left when the request runs past the end
// (and reports 0x16 then), advances the position and returns the count read through pRead.
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma function(memcpy)

struct sub_0000000140DB4040_Stream
{
    char pad0x000[0x2C];
    unsigned int nSize;                     // 0x2C
    char pad0x030[0x1DC];
    unsigned int nPosition;                 // 0x20C
    const unsigned char* pData;             // 0x210
};

// 0x0000000140DB4040
int sub_0000000140DB4040(sub_0000000140DB4040_Stream* pStream, void* pDest, unsigned int nBytes, unsigned int* pRead)
{
    unsigned int nPosition = pStream->nPosition;
    int nResult = 0;
    if (pStream->nSize < nPosition + nBytes)
    {
        nBytes = pStream->nSize - nPosition;
        nResult = 0x16;
    }
    memcpy(pDest, pStream->pData + nPosition, nBytes);
    *pRead = nBytes;
    pStream->nPosition += nBytes;
    return nResult;
}
