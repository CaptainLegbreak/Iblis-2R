// 0x000000014071CC80  lane 2r-djd1
// Writes a varint field to an array: the tag (field number, wire type 0) and then an 8-bit value as a varint;
// protobuf 2.6's inline WriteTagToArray and WriteVarint32ToArray with the out-of-line writer for long values.
unsigned char* sub_0000000140A6B9B0(unsigned nValue, unsigned char* pTarget);

inline unsigned char* WriteTagToArray_14071CC80(unsigned nValue, unsigned char* pTarget)
{
    if (nValue < (1 << 7))
    {
        pTarget[0] = static_cast<unsigned char>(nValue);
        return pTarget + 1;
    }
    else if (nValue < (1 << 14))
    {
        pTarget[0] = static_cast<unsigned char>(nValue | 0x80);
        pTarget[1] = static_cast<unsigned char>(nValue >> 7);
        return pTarget + 2;
    }
    return sub_0000000140A6B9B0(nValue, pTarget);
}

inline unsigned char* WriteVarint32ToArray_14071CC80(unsigned nValue, unsigned char* pTarget)
{
    if (nValue < 0x80)
    {
        *pTarget = static_cast<unsigned char>(nValue);
        return pTarget + 1;
    }
    return sub_0000000140A6B9B0(nValue, pTarget);
}

// 0x000000014071CC80
unsigned char* sub_000000014071CC80(int nFieldNumber, unsigned char nValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray_14071CC80(static_cast<unsigned>(nFieldNumber) << 3, pTarget);
    return WriteVarint32ToArray_14071CC80(nValue, pTarget);
}
