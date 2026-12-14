typedef unsigned long long size_t;
extern "C" void* memcpy(void* pDest, const void* pSrc, size_t nSize);
#pragma intrinsic(memcpy)

struct Result_141337EC0
{
    void* pError;
    void* pExtra;
};
struct Owner_141337EC0
{
    Result_141337EC0 Check(void* pContext);   // 0x00000001404F14E0
};
struct Buffer_141337EC0
{
    char* pData;
    size_t nSize;
};
void sub_00000001402318F0(Buffer_141337EC0* pBuffer, char* pFirst, char* pLast);   // 0x00000001402318F0

struct Stream_141337EC0
{
    char* pOwner;                       // 0x00
    Buffer_141337EC0 tBuffer;           // 0x08
    char pad18[0x1E8 - 0x18];
    char tContext[8];                   // 0x1E8
};

// Reads up to nSize * nCount bytes from the stream's buffer into pDest and drops them from the buffer.
// 0x0000000141337EC0
size_t sub_0000000141337EC0(void* pDest, size_t nSize, size_t nCount, Stream_141337EC0* pStream)
{
    if (!pStream)
        return 0;
    if (reinterpret_cast<Owner_141337EC0*>(pStream->pOwner + 0xB0)->Check(pStream->tContext).pError)
        return 0;
    size_t nBytes = nSize * nCount;
    if (pStream->tBuffer.nSize < nBytes)
        nBytes = pStream->tBuffer.nSize;
    memcpy(pDest, pStream->tBuffer.pData, nBytes);
    sub_00000001402318F0(&pStream->tBuffer, pStream->tBuffer.pData, pStream->tBuffer.pData + nBytes);
    return nBytes;
}
