struct Bytes_1412E61E0
{
    char aUnk00[0x10];
    unsigned char* pData;                   // 0x10
};

// A 32-byte mask; its last eight bytes double as a whole-word flag.
union Mask_1412E61E0
{
    unsigned char aBytes[32];
    struct
    {
        char aUnk00[0x18];
        long long nLast;                    // 0x18
    };

    void sub_00000001412E61E0(unsigned int nOffset, unsigned int nCount, const Bytes_1412E61E0* __restrict pSource);
};

// ORs the complement of nCount bytes of the source (from nOffset) into the mask; a mask not filled whole has its
// last eight bytes set. (__restrict on the source keeps its data pointer out of the overlap check, as in the original.)
// 0x00000001412E61E0
void Mask_1412E61E0::sub_00000001412E61E0(unsigned int nOffset, unsigned int nCount, const Bytes_1412E61E0* __restrict pSource)
{
    for (unsigned int i = 0; i < nCount; ++i)
        aBytes[i] |= ~pSource->pData[nOffset + i];
    if (nCount != 32)
        nLast = -1;
}
