// Returns the value worked out for a position, cached for the last position asked: the count passed on is the
// source's count, cut back so it does not run past the limit unless the high flag byte is set.
struct Source_140B1CF50
{
    char unk0x00[0x294];
    unsigned int nCount;                    // 0x294
};

struct Reader_140B1CF50
{
    char unk0x00[0x130];
    Source_140B1CF50* pSource;              // 0x130
    char unk0x138[0x144 - 0x138];
    unsigned int nLimit;                    // 0x144
    unsigned int nFlags;                    // 0x148
    char unk0x14C[0x228 - 0x14C];
    void* pBuffer;                          // 0x228
    unsigned int nCachedPosition;           // 0x230
    unsigned int nCachedValue;              // 0x234
};

unsigned int sub_0000000140B1CDF0(Reader_140B1CF50* pReader, unsigned int nPosition, void* pBuffer, unsigned int nCount);   // 0x0000000140B1CDF0

// 0x0000000140B1CF50
unsigned int sub_0000000140B1CF50(Reader_140B1CF50* pReader, unsigned int nPosition)
{
    if (pReader->nCachedPosition == nPosition)
        return pReader->nCachedValue;

    unsigned int nCount = pReader->pSource->nCount;
    if (nPosition + nCount > pReader->nLimit && !(pReader->nFlags & 0xFF00))
        nCount = pReader->nLimit - nPosition;

    pReader->nCachedPosition = nPosition;
    pReader->nCachedValue = sub_0000000140B1CDF0(pReader, nPosition, pReader->pBuffer, nCount);
    return pReader->nCachedValue;
}
