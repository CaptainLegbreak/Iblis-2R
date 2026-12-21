struct Message_14141B4A0
{
    void* pVtbl;                    // 0x00
    void* p08;                      // 0x08
    int nUnknownFieldsSize;         // 0x10
    char pad14[0x1c];               // 0x14
    unsigned aHasBits[1];           // 0x30
    int nCachedSize;                // 0x34
    unsigned nFirst;                // 0x38
    unsigned nSecond;               // 0x3C
};

// Message size: a tag byte and the varint of each set uint32 field (0x38, 0x3C), plus the unknown fields; caches and returns it.
// 0x000000014141B4A0
int sub_000000014141B4A0(Message_14141B4A0* pMessage)
{
    int nTotalSize = 0;
    unsigned nBits = pMessage->aHasBits[0];
    if (nBits & 0xffu)
    {
        if (nBits & 1u)
        {
            unsigned nValue = pMessage->nFirst;
            int nSize;
            if (nValue < 0x80)
                nSize = 1;
            else if (nValue < 0x4000)
                nSize = 2;
            else if (nValue < 0x200000)
                nSize = 3;
            else
                nSize = nValue < 0x10000000 ? 4 : 5;
            nTotalSize += nSize + 1;
        }
        if (static_cast<bool>((nBits >> 1) & 1))
        {
            unsigned nValue = pMessage->nSecond;
            int nSize;
            if (nValue < 0x80)
                nSize = 1;
            else if (nValue < 0x4000)
                nSize = 2;
            else if (nValue < 0x200000)
                nSize = 3;
            else
                nSize = nValue < 0x10000000 ? 4 : 5;
            nTotalSize += nSize + 1;
        }
    }
    nTotalSize += pMessage->nUnknownFieldsSize;
    pMessage->nCachedSize = nTotalSize;
    return nTotalSize;
}
