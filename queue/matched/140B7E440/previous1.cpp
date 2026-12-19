extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

struct Stream_140B7E440
{
    char aUnk00[0x8];
    unsigned long long nPos;    // 0x08
    unsigned long long nEnd;    // 0x10
    unsigned char aData[1];     // 0x18
};

struct Owner_140B7E440
{
    char aUnk00[0xA0];
    Stream_140B7E440 tStream;   // 0xA0
};

// Reads up to the requested number of bytes from the owner's memory stream; asking for none returns -2.
// 0x0000000140B7E440
unsigned long long sub_0000000140B7E440(void* pDest, unsigned long long nSize, void* pUnused, Owner_140B7E440* pOwner)
{
    Stream_140B7E440* pStream = &pOwner->tStream;
    unsigned long long nPos = pStream->nPos;
    unsigned long long nLeft = pStream->nEnd - nPos;
    if (!nSize)
    {
        return static_cast<unsigned long long>(-2);
    }
    nSize = nSize > nLeft ? nLeft : nSize;
    if (nSize)
    {
        memcpy(pDest, &pStream->aData[nPos], nSize);
        nPos = pStream->nPos;
    }
    pStream->nPos = nPos + nSize;
    return nSize;
}
