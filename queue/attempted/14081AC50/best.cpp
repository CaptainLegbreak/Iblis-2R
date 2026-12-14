struct ProtoText_14081AC50
{
    const char* pData;              // 0x00
    unsigned int nSize;             // 0x08
};

struct UnknownFields_14081AC50
{
    void* pUnknown00;               // 0x00
    void* pFields;                  // 0x08
};

struct Metadata_14081AC50
{
    UnknownFields_14081AC50* pUnknown;   // 0x00
};

int sub_0000000140A6CFB0(Metadata_14081AC50* pMetadata);

struct Message_14081AC50
{
    const void* pVtbl;              // 0x00
    Metadata_14081AC50 tMetadata;   // 0x08
    unsigned aHasBits[1];           // 0x10
    int nCachedSize;                // 0x14
    ProtoText_14081AC50* pText;     // 0x18
};

// Message size: a tag byte, the length varint and the bytes of the text field when set, two bytes for the bool field
// when set, plus the unknown fields; caches and returns it.
// 0x000000014081AC50
int sub_000000014081AC50(Message_14081AC50* pMessage)
{
    int nTotalSize = 0;
    unsigned nBits = pMessage->aHasBits[0];
    if (nBits & 0xffu)
    {
        if (nBits & 1u)
        {
            unsigned nLength = pMessage->pText->nSize;
            int nSize;
            if (nLength < 0x80)
                nSize = 1;
            else if (nLength < 0x4000)
                nSize = 2;
            else if (nLength < 0x200000)
                nSize = 3;
            else
                nSize = nLength < 0x10000000 ? 4 : 5;
            nTotalSize += nLength + 1 + nSize;
        }
        if (nBits & 2u)
            nTotalSize += 2;
    }
    UnknownFields_14081AC50* pUnknown = pMessage->tMetadata.pUnknown;
    if (pUnknown && pUnknown->pFields)
        nTotalSize += sub_0000000140A6CFB0(&pMessage->tMetadata);
    pMessage->nCachedSize = nTotalSize;
    return nTotalSize;
}
