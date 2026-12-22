extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct Buffer_140807CA0
{
    char* pData;                    // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nPosition;         // 0x0C

    __forceinline void Take(void* pDst, unsigned int nBytes)
    {
        memcpy(pDst, pData + nPosition, nBytes);
        nPosition += nBytes;
    }
};

struct Reader_140807CA0
{
    void* p00;                      // 0x00
    Buffer_140807CA0 tBuffer;       // 0x08
};

// Reads the bytes asked for, or nothing when fewer are left.
// 0x0000000140807CA0
unsigned int sub_0000000140807CA0(Reader_140807CA0* pReader, void* pDst, unsigned long long nBytes)
{
    if (pReader->tBuffer.nPosition + (unsigned int)nBytes > pReader->tBuffer.nSize)
        return 0;
    pReader->tBuffer.Take(pDst, (unsigned int)nBytes);
    return (unsigned int)nBytes;
}
