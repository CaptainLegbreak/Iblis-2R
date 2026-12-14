struct Message_14124D5C0
{
    char pad_0000[0x8];     // 0x00
    void* pRepeated;        // 0x08
    unsigned int nHasBits;  // 0x10
    int nCachedSize;        // 0x14
    union
    {
        unsigned int nValue;
        void* pMessage;
    };                      // 0x18
    int nCase;              // 0x20
};

int sub_000000014118E1C0(void* pMessage);   // 0x000000014118E1C0
int sub_0000000140A6CFB0(void** ppRepeated);   // 0x0000000140A6CFB0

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

// Serialized size of a one-of (case 1: uint32 varint, case 2: sub-message) plus unknown fields; caches it.
// 0x000000014124D5C0
int sub_000000014124D5C0(Message_14124D5C0* pMessage)
{
    int nSize = 0;
    switch (pMessage->nCase)
    {
    case 1:
        nSize = 1 + VarintSize32(pMessage->nValue);
        break;
    case 2:
        nSize = 1 + sub_000000014118E1C0(pMessage->pMessage);
        break;
    }
    void** ppRepeated = &pMessage->pRepeated;
    if (*ppRepeated && ((void**)*ppRepeated)[1])
        nSize += sub_0000000140A6CFB0(ppRepeated);
    pMessage->nCachedSize = nSize;
    return nSize;
}
