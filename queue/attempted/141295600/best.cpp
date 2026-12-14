unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0

struct Message_141295600
{
    void* pVtbl;                            // 0x00
    void* pUnknownFields;                   // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
};

unsigned char* sub_00000001412933E0(const Message_141295600* pMessage, unsigned char* pTarget);   // 0x00000001412933E0

// protobuf's WireFormatLite::WriteMessageNoVirtualToArray: the length-delimited tag, the cached size, then the body.
// 0x0000000141295600
unsigned char* sub_0000000141295600(int nField, const Message_141295600* pMessage, unsigned char* pTarget)
{
    unsigned int nTag = (nField << 3) | 2;
    if (nTag < 0x80)
    {
        *pTarget = (unsigned char)nTag;
        pTarget += 1;
    }
    else if (nTag < 0x4000)
    {
        pTarget[0] = (unsigned char)(nTag | 0x80);
        pTarget[1] = (unsigned char)(nTag >> 7);
        pTarget += 2;
    }
    else
    {
        pTarget = sub_0000000140A6B9B0(nTag, pTarget);
    }

    unsigned int nSize = pMessage->nCachedSize;
    if (nSize < 0x80)
    {
        *pTarget = (unsigned char)nSize;
        pTarget += 1;
    }
    else
    {
        pTarget = sub_0000000140A6B9B0(nSize, pTarget);
    }
    return sub_00000001412933E0(pMessage, pTarget);
}
