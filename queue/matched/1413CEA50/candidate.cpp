struct Message_1413CEA50
{
    void* pVtbl;                    // 0x00
    void* p08;                      // 0x08
    int nUnknownFieldsSize;         // 0x10
    char pad14[0x1c];               // 0x14
    unsigned aHasBits[1];           // 0x30
    int nCachedSize;                // 0x34
    unsigned nValue;                // 0x38
};

inline unsigned long long VarintSize32_1413CEA50(unsigned nValue)
{
    if (nValue < (1u << 7))
        return 1;
    if (nValue < (1u << 14))
        return 2;
    if (nValue < (1u << 21))
        return 3;
    if (nValue < (1u << 28))
        return 4;
    return 5;
}

// 0x00000001413CEA50
// Message size: one tag byte and the varint of the field at 0x38 when its has-bit is set, plus the unknown fields; caches and returns it.
int sub_00000001413CEA50(Message_1413CEA50* pMessage)
{
    int nTotalSize = 0;
    if (pMessage->aHasBits[0] & 0xffu)
    {
        if (pMessage->aHasBits[0] & 1u)
        {
            unsigned nValue = pMessage->nValue;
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
