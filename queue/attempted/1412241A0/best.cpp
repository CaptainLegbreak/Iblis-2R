struct Metadata_1412241A0
{
    void* p00;
    void* pUnknownFields;                   // 0x08
};

struct Message_1412241A0
{
    void* pVtbl;                            // 0x00
    Metadata_1412241A0* pMetadata;          // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
};

int sub_0000000140A6CFB0(Metadata_1412241A0** ppMetadata);   // 0x0000000140A6CFB0

// ByteSize of a message with three optional four-byte fields (tag plus fixed32 each), plus the unknown fields;
// caches the total.
// 0x00000001412241A0
int sub_00000001412241A0(Message_1412241A0* pMessage)
{
    int nTotal = 0;
    unsigned int nHasBits = pMessage->nHasBits;
    if (nHasBits & 0xFF)
    {
        nTotal = (nHasBits & 1) ? 5 : 0;
        if (nHasBits & 2)
            nTotal += 5;
        if (nHasBits & 4)
            nTotal += 5;
    }
    Metadata_1412241A0* pMetadata = pMessage->pMetadata;
    if (pMetadata && pMetadata->pUnknownFields)
        nTotal += sub_0000000140A6CFB0(&pMessage->pMetadata);
    pMessage->nCachedSize = nTotal;
    return nTotal;
}
