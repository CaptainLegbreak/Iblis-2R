// Source by chat 2r-8hy5 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
inline unsigned Varint_1413C1B80(unsigned n)
{
    if (n < 0x80)
        return 1;
    if (n < 0x4000)
        return 2;
    if (n < 0x200000)
        return 3;
    return n < 0x10000000 ? 4 : 5;
}

struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

inline unsigned StringSize_1413C1B80(const String_14074CA20* pValue)
{
    unsigned nSize = (unsigned)pValue->nSize;
    return Varint_1413C1B80(nSize) + nSize;
}

struct Message_1413C1B80
{
    void* pVtbl;                        // 0x00
    char aUnk08[0x08];
    unsigned int nExtraSize;            // 0x10
    char aUnk14[0x1C];
    unsigned int nHasBits;              // 0x30
    unsigned int nCachedSize;           // 0x34
    String_14074CA20* pName;            // 0x38 (field 1)
    String_14074CA20** ppValues;        // 0x40 (field 2, repeated)
    int nValues;                        // 0x48
};

// ByteSize(): an optional string (field 1) and a repeated string (field 2), plus the size already recorded at
// +0x10; stores the total as the cached size and returns it.
// 0x00000001413C1B80
unsigned sub_00000001413C1B80(Message_1413C1B80* pThis)
{
    unsigned nTotal = 0;
    unsigned nFlags = pThis->nHasBits;
    bool bAny = (nFlags & 0xFF) != 0;
    if (static_cast<unsigned char>(nFlags) & bAny)
        nTotal = 1 + StringSize_1413C1B80(pThis->pName);
    nTotal += 1 * pThis->nValues;
    for (int i = 0; i < pThis->nValues; ++i)
        nTotal += StringSize_1413C1B80(pThis->ppValues[i]);
    nTotal += pThis->nExtraSize;
    pThis->nCachedSize = nTotal;
    return nTotal;
}
