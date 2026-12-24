// Reads a big-endian signed integer of 1 to 8 bytes at nOffset through the reader (first byte sign-extended) into
// *pValue. Returns 0, the reader's negative error, or -2 for bad arguments.
struct IReader_00000001407689C0
{
    virtual int Read(long long nOffset, long long nCount, void* pBuffer);
};

// 0x00000001407689C0
int sub_00000001407689C0(IReader_00000001407689C0* pReader, long long nOffset, long long nSize, long long* pValue)
{
    if (!pReader || nOffset < 0 || nSize < 1 || nSize > 8)
        return -2;
    signed char nFirst = 0;
    int nResult = pReader->Read(nOffset, 1, &nFirst);
    if (nResult < 0)
        return nResult;
    ++nOffset;
    long long nValue = nFirst;
    for (int i = 1; i < nSize; ++i)
    {
        unsigned char nByte;
        nResult = pReader->Read(nOffset, 1, &nByte);
        if (nResult < 0)
            return nResult;
        nValue = (nValue << 8) | nByte;
        ++nOffset;
    }
    *pValue = nValue;
    return 0;
}
