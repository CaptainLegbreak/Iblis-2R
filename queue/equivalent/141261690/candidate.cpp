struct Bytes_141261690
{
    char aUnk00[0x10];
    unsigned char* pData;                   // 0x10
};

// A 32-byte mask; its last eight bytes double as a whole-word flag.
union Mask_141261690
{
    unsigned char aBytes[32];
    struct
    {
        char aUnk00[0x18];
        long long nLast;                    // 0x18
    };

    void sub_0000000141261690(unsigned int nOffset, unsigned int nCount, const Bytes_141261690* __restrict pSource);
};

// ORs the complement of nCount bytes of the source (from nOffset) into the mask; a mask not filled whole has its
// last eight bytes set. (__restrict on the source keeps its data pointer out of the overlap check, as in the original.)
// 0x0000000141261690
void Mask_141261690::sub_0000000141261690(unsigned int nOffset, unsigned int nCount, const Bytes_141261690* __restrict pSource)
{
    for (unsigned int i = 0; i < nCount; ++i)
        aBytes[i] |= ~pSource->pData[nOffset + i];
    if (nCount != 32)
        nLast = -1;
}
