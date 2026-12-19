// Length-delimited size of a message (its ByteSize, cached, plus the varint of that size): two bytes for the bool at
// has-bit 0, one tag byte and the int32 size of the field at 0x1C for has-bit 1, plus the unknown fields' size.
inline int VarintSize32_000000014118FC60(unsigned int nValue)
{
    if (nValue < (1 << 7))
        return 1;
    if (nValue < (1 << 14))
        return 2;
    if (nValue < (1 << 21))
        return 3;
    if (nValue < (1 << 28))
        return 4;
    return 5;
}

inline int Int32Size_000000014118FC60(int nValue)
{
    if (nValue < 0)
        return 10;
    return VarintSize32_000000014118FC60(static_cast<unsigned int>(nValue));
}

struct UnknownFieldSet_000000014118FC60
{
    void* pFields;                          // 0x00 (vector of fields)
};
int sub_0000000140A6CFB0(const UnknownFieldSet_000000014118FC60* pUnknownFields);   // 0x0000000140A6CFB0

struct FieldVector_000000014118FC60
{
    void* pBegin;
    void* pEnd;
};

struct Message_000000014118FC60
{
    void* pVtbl;                                    // 0x00
    UnknownFieldSet_000000014118FC60 tUnknownFields; // 0x08
    unsigned int aHasBits[1];                       // 0x10
    int nCachedSize;                                // 0x14
    bool bFlag;                                     // 0x18
    int nValue;                                     // 0x1C

    __forceinline int ByteSize()
    {
        int nTotalSize = 0;
        if (aHasBits[0] & 0xffu)
        {
            if (aHasBits[0] & 0x1u)
                nTotalSize += 1 + 1;
            if (aHasBits[0] & 0x2u)
                nTotalSize += 1 + Int32Size_000000014118FC60(nValue);
        }
        FieldVector_000000014118FC60* pFields = static_cast<FieldVector_000000014118FC60*>(tUnknownFields.pFields);
        if (pFields && pFields->pEnd)
            nTotalSize += sub_0000000140A6CFB0(&tUnknownFields);
        nCachedSize = nTotalSize;
        return nTotalSize;
    }
};

// 0x000000014118FC60
int sub_000000014118FC60(Message_000000014118FC60* pMessage)
{
    int nSize = pMessage->ByteSize();
    return VarintSize32_000000014118FC60(nSize) + nSize;
}
