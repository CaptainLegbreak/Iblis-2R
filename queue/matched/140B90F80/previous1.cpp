extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Stream_140B90F80
{
    unsigned char aUnknown00[0x11F0];
    unsigned long long nPosition;    // 0x11F0
    unsigned char* pData;            // 0x11F8
    unsigned long long nSize;        // 0x1200
};

template <class T> inline const T& Min(const T& a, const T& b) { return a >= b ? b : a; }

// fread-style callback over an in-memory buffer: copies up to nElementSize * nCount bytes and advances.
// 0x0000000140B90F80
unsigned long long sub_0000000140B90F80(void* pDest, unsigned long long nElementSize, unsigned long long nCount, Stream_140B90F80* pStream)
{
    unsigned long long nBytes = nElementSize * nCount;
    unsigned long long nLeft = pStream->nSize - pStream->nPosition;
    nBytes = Min(nBytes, nLeft);
    if (nBytes)
    {
        memcpy(pDest, pStream->pData + pStream->nPosition, nBytes);
        pStream->nPosition += nBytes;
    }
    return nBytes;
}
