struct StringBuf_140326BD0
{
    const void* pVtbl;                  // 0x00
    char* pGetBegin;                    // 0x08
    char* pGetNext;                     // 0x10
    char* pGetEnd;                      // 0x18
    char* pPutBegin;                    // 0x20
    char* pPutNext;                     // 0x28
    char* pPutEnd;                      // 0x30
    char* pBuffer;                      // 0x38
    unsigned long long nSize;           // 0x40
    unsigned long long nCapacity;       // 0x48  top bit: the buffer is not owned
    char _unk50[0x10];
    unsigned int nMode;                 // 0x60

    __forceinline void SetGet(char* pBegin, char* pNext, char* pEnd)
    {
        pGetEnd = pEnd;
        pGetNext = pNext;
        pGetBegin = pBegin;
    }
    __forceinline void SetPut(char* pBegin, char* pNext, char* pEnd)
    {
        pPutBegin = pBegin;
        pPutNext = pNext;
        pPutEnd = pEnd;
    }
};

// Points the get area (when reading) and the put area (when writing) at the buffer, at the given offsets.
// 0x0000000140326BD0
void sub_0000000140326BD0(StringBuf_140326BD0* pBuf, unsigned long long nGetOffset, unsigned long long nPutOffset)
{
    unsigned int nMode = pBuf->nMode;
    if (nMode & 8)
        pBuf->SetGet(pBuf->pBuffer, pBuf->pBuffer + nGetOffset, pBuf->pBuffer + pBuf->nSize);
    else
        pBuf->SetGet(0, 0, 0);
    if (nMode & 0x10)
        pBuf->SetPut(pBuf->pBuffer, pBuf->pBuffer + nPutOffset, pBuf->pBuffer + (pBuf->nCapacity & 0x7fffffffffffffffull));
    else
        pBuf->SetPut(0, 0, 0);
}
