struct ChildRef_141178080
{
    void* pChild;
    int Measure();   // 0x0000000140A6CFB0
};

struct Message_141178080
{
    void* pVtbl;                            // 0x00
    ChildRef_141178080 tUnknown;                   // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14

    int ByteSize();
};

// 0x0000000141178080
int Message_141178080::ByteSize()
{
    int nTotal = 0;
    if (nHasBits & 0xFF)
    {
        nTotal = (nHasBits & 1) ? 5 : 0;
        if (nHasBits & 2)
            nTotal += 5;
    }
    if (tUnknown.pChild && ((void**)tUnknown.pChild)[1])
        nTotal += tUnknown.Measure();
    nCachedSize = nTotal;
    return nTotal;
}
