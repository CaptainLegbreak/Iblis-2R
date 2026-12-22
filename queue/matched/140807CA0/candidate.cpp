extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct Reader_140807CA0
{
    char pad_0000[0x8];     // 0x00
    char* pData;            // 0x08
    unsigned int nSize;     // 0x10
    unsigned int nPosition; // 0x14
};

// 0x0000000140807CA0
unsigned long long sub_0000000140807CA0(Reader_140807CA0* pReader, void* pDst, unsigned long long nBytes)
{
    // non-original: a lambda around the code; the original probably inlined a helper here
    return [&]() -> unsigned long long
    {
    if (pReader->nPosition + (unsigned int)nBytes > pReader->nSize)
    {
        return 0;
    }
    memcpy(pDst, pReader->pData + pReader->nPosition, (unsigned int)nBytes);
    pReader->nPosition += (unsigned int)nBytes;
    return (unsigned int)nBytes;
    }();
}
