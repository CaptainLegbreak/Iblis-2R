// protobuf 2.x generated Message::ByteSize() for a message with two 64-bit varint fields and one bool.
int sub_0000000140A6BCC0(unsigned long long nValue);   // 0x0000000140A6BCC0 CodedOutputStream::VarintSize64

struct UnknownFieldList_14072FF10
{
    void* pData;
    unsigned long long nCount;
};

struct UnknownFieldSet_14072FF10
{
    UnknownFieldList_14072FF10* pFields;
    bool empty() const { return pFields == nullptr || pFields->nCount == 0; }
};

int sub_0000000140A6CFB0(const UnknownFieldSet_14072FF10* pUnknown);   // 0x0000000140A6CFB0 WireFormat::ComputeUnknownFieldsSize

struct Message_14072FF10
{
    void* pVtbl;                                // 0x00
    UnknownFieldSet_14072FF10 tUnknownFields;   // 0x08
    unsigned int nHasBits;                      // 0x10
    int nCachedSize;                            // 0x14
    unsigned long long nFirst;                  // 0x18
    unsigned long long nSecond;                 // 0x20
};

// 0x000000014072FF10
int sub_000000014072FF10(Message_14072FF10* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFFu)
    {
        if (pThis->nHasBits & 0x1u)
            nTotal += 1 + sub_0000000140A6BCC0(pThis->nFirst);
        if (pThis->nHasBits & 0x2u)
            nTotal += 1 + sub_0000000140A6BCC0(pThis->nSecond);
        if (pThis->nHasBits & 0x4u)
            nTotal += 1 + 1;
    }
    if (!pThis->tUnknownFields.empty())
        nTotal += sub_0000000140A6CFB0(&pThis->tUnknownFields);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
