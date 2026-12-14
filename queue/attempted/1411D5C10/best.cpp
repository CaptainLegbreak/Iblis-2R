struct Message_1411D5C10
{
    char pad_0000[0x8];     // 0x00
    void* pRepeated;        // 0x08
    unsigned int nHasBits;  // 0x10
    int nCachedSize;        // 0x14
    void* pName;            // 0x18
    unsigned int nValue;    // 0x20
};

int sub_0000000140A6BCC0(void* pName);   // 0x0000000140A6BCC0
int sub_0000000140A6CFB0(void** ppRepeated);   // 0x0000000140A6CFB0

// Bytes a 32-bit varint takes.
inline int VarintSize32(unsigned int nValue)
{
    if (nValue < 0x80)
        return 1;
    if (nValue < 0x4000)
        return 2;
    if (nValue < 0x200000)
        return 3;
    if (nValue < 0x10000000)
        return 4;
    return 5;
}

// Serialized size: the name string, the 32-bit value and any unknown fields; caches it.
// 0x00000001411D5C10
int sub_00000001411D5C10(Message_1411D5C10* pMessage)
{
    int nSize = 0;
    if ((unsigned char)pMessage->nHasBits)
    {
        if (pMessage->nHasBits & 1)
            nSize = sub_0000000140A6BCC0(pMessage->pName) + 1;
        if (pMessage->nHasBits & 2)
            nSize += 1 + VarintSize32(pMessage->nValue);
    }
    void** ppRepeated = &pMessage->pRepeated;
    if (*ppRepeated && ((void**)*ppRepeated)[1])
        nSize += sub_0000000140A6CFB0(ppRepeated);
    pMessage->nCachedSize = nSize;
    return nSize;
}
