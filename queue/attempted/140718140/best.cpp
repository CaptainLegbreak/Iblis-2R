unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0

struct Message_140718140
{
    void* pVtbl;                            // 0x00
    void* pInternal;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
};

unsigned char* sub_00000001407516D0(const Message_140718140* pMessage, unsigned char* pTarget);   // 0x00000001407516D0

// 0x0000000140718140
unsigned char* sub_0000000140718140(int nField, const Message_140718140* pMessage, unsigned char* pTarget)
{
    unsigned int nTag = (nField << 3) | 2;
    if (nTag < 0x80)
    {
        *pTarget++ = (unsigned char)nTag;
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
        *pTarget++ = (unsigned char)nSize;
    else
        pTarget = sub_0000000140A6B9B0(nSize, pTarget);
    return sub_00000001407516D0(pMessage, pTarget);
}
