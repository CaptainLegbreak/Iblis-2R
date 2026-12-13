struct ChildRef_1411C5940
{
    void* pChild;
    int Measure();   // 0x0000000140A6CFB0
};

struct Message_1411C5940
{
    void* pVtbl;                            // 0x00
    ChildRef_1411C5940 tUnknown;                   // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14

    int ByteSize();
};

// 0x00000001411C5940
int Message_1411C5940::ByteSize()
{
    int nTotal = 0;
    if (nHasBits & 0xFF)
    {
        nTotal = (nHasBits & 1) ? 9 : 0;
        if (nHasBits & 2)
            nTotal += 9;
    }
    if (tUnknown.pChild && ((void**)tUnknown.pChild)[1])
        nTotal += tUnknown.Measure();
    nCachedSize = nTotal;
    return nTotal;
}
