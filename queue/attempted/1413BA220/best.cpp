unsigned long long sub_0000000140A6BCC0(void* pString);   // 0x0000000140A6BCC0

struct Sized_1413BA220
{
    void* p00;          // 0x00
    unsigned nSize;     // 0x08
};

struct Message_1413BA220
{
    void* pVtbl;                    // 0x00
    void* p08;                      // 0x08
    int nUnknownFieldsSize;         // 0x10
    char pad14[0x1c];               // 0x14
    unsigned aHasBits[1];           // 0x30
    int nCachedSize;                // 0x34
    void* pString;                  // 0x38
    Sized_1413BA220* pBytes;        // 0x40
};

// Message size: a tag byte and the string at 0x38 when has-bit 0 is set, a tag byte, the length varint and the bytes
// at 0x40 when has-bit 1 is set, plus the unknown fields; caches and returns it.
// 0x00000001413BA220
int sub_00000001413BA220(Message_1413BA220* pMessage)
{
    int nTotalSize = 0;
    unsigned nHasBits = pMessage->aHasBits[0];
    if (nHasBits & 0xffu)
    {
        if (nHasBits & 1u)
            nTotalSize += 1 + (int)sub_0000000140A6BCC0(pMessage->pString);
        if (nHasBits & 2u)
        {
            unsigned nValue = pMessage->pBytes->nSize;
            int nSize;
            if (nValue < 0x80)
                nSize = 1;
            else if (nValue < 0x4000)
                nSize = 2;
            else if (nValue < 0x200000)
                nSize = 3;
            else
                nSize = nValue < 0x10000000 ? 4 : 5;
            nTotalSize += 1 + nValue + nSize;
        }
    }
    nTotalSize += pMessage->nUnknownFieldsSize;
    pMessage->nCachedSize = nTotalSize;
    return nTotalSize;
}
