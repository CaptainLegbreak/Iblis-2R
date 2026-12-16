struct Element_1413D02C0
{
    void* pVtbl;                    // 0x00
    unsigned nCachedSize;           // 0x08
};

struct Message_1413D02C0
{
    void* pVtbl;                    // 0x00
    void* p08;                      // 0x08
    int nUnknownFieldsSize;         // 0x10
    char pad14[0x1c];               // 0x14
    unsigned aHasBits[1];           // 0x30
    int nCachedSize;                // 0x34
    Element_1413D02C0** ppElements; // 0x38
    int nElements;                  // 0x40
};

// Message size: for each element of the repeated message field, one tag byte, the varint of its cached size and the size itself, plus the unknown fields; caches and returns it.
// 0x00000001413D02C0
int sub_00000001413D02C0(Message_1413D02C0* pMessage)
{
    int nCount = pMessage->nElements;
    int nTotalSize = nCount;
    if (nCount > 0)
    {
        for (unsigned i = 0; i < static_cast<unsigned>(nCount); ++i)
        {
            unsigned nValue = pMessage->ppElements[i]->nCachedSize;
            int nSize;
            if (nValue < 0x80)
                nSize = 1;
            else if (nValue < 0x4000)
                nSize = 2;
            else if (nValue < 0x200000)
                nSize = 3;
            else
                nSize = nValue < 0x10000000 ? 4 : 5;
            nTotalSize += nValue + nSize;
        }
    }
    nTotalSize += pMessage->nUnknownFieldsSize;
    pMessage->nCachedSize = nTotalSize;
    return nTotalSize;
}
