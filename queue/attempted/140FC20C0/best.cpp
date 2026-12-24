// Resizes the object's three buffers for nCount entries: the first to nCount, the second to nCount times the stride,
// and in mode 2 the third to twice that; true only if every buffer could grow.

struct Buffer_14077C8A0;

bool sub_00000001407792A0(Buffer_14077C8A0* pThis, unsigned int nCapacity);   // 0x00000001407792A0

struct Buffer_14077C8A0
{
    unsigned int* pData;            // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C
};

// Sets the size, growing the storage by half again (plus 8) when it is too small.
inline bool Buffer_Resize_140FC20C0(Buffer_14077C8A0* pBuffer, unsigned int nSize)
{
    if (nSize > pBuffer->nSize)
    {
        if (!pBuffer->nCapacity)
        {
            if (!sub_00000001407792A0(pBuffer, nSize))
                return false;
        }
        else if (nSize > pBuffer->nCapacity)
        {
            unsigned int nCapacity = !nSize ? 8 : nSize + 8 + nSize / 2;
            if (nCapacity < nSize || !sub_00000001407792A0(pBuffer, nCapacity))
                return false;
        }
    }
    pBuffer->nSize = nSize;
    return true;
}

// The same with one call to grow the storage.
inline bool Buffer_Resize2_140FC20C0(Buffer_14077C8A0* pBuffer, unsigned int nSize)
{
    if (nSize > pBuffer->nSize)
    {
        unsigned int nCapacity = nSize;
        if (pBuffer->nCapacity)
        {
            if (nSize <= pBuffer->nCapacity)
                goto done;
            nCapacity = !nSize ? 8 : nSize + 8 + nSize / 2;
            if (nCapacity < nSize)
                return false;
        }
        if (!sub_00000001407792A0(pBuffer, nCapacity))
            return false;
    }
done:
    pBuffer->nSize = nSize;
    return true;
}

struct Buffers_140FC20C0
{
    char aUnknown00[0x10];
    int nMode;                          // 0x10
    unsigned int nStride;               // 0x14
    Buffer_14077C8A0 tBuffer18;         // 0x18
    Buffer_14077C8A0 tBuffer28;         // 0x28
    Buffer_14077C8A0 tBuffer38;         // 0x38
};

// 0x0000000140FC20C0
bool sub_0000000140FC20C0(Buffers_140FC20C0* pBuffers, unsigned int nCount)
{
    bool bResult = Buffer_Resize_140FC20C0(&pBuffers->tBuffer18, nCount);
    nCount *= pBuffers->nStride;
    bResult = (int)bResult & (int)Buffer_Resize2_140FC20C0(&pBuffers->tBuffer28, nCount);
    if (pBuffers->nMode == 2)
        bResult &= Buffer_Resize_140FC20C0(&pBuffers->tBuffer38, nCount * 2);
    return bResult;
}
