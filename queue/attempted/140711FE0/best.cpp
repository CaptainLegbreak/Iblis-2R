// protobuf 2.x WireFormatLite::WriteInt64ToArray (WriteUInt64ToArray compiles to the same bytes):
// a varint tag (wire type 0) written with CodedOutputStream::WriteTagToArray's inline fast paths,
// then the 64-bit varint value.
unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);    // 0x0000000140A6B9B0 CodedOutputStream::WriteVarint32FallbackToArray
unsigned char* sub_0000000140A6BAE0(unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140A6BAE0 CodedOutputStream::WriteVarint64ToArray

inline unsigned char* WriteTagToArray_140711FE0(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < (1 << 7))
    {
        pTarget[0] = (unsigned char)nValue;
        return pTarget + 1;
    }
    else if (nValue < (1 << 14))
    {
        pTarget[0] = (unsigned char)(nValue | 0x80);
        pTarget[1] = (unsigned char)(nValue >> 7);
        return pTarget + 2;
    }
    else
    {
        return sub_0000000140A6B9B0(nValue, pTarget);
    }
}

// 0x0000000140711FE0
unsigned char* sub_0000000140711FE0(int nFieldNumber, long long nValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray_140711FE0((unsigned int)(nFieldNumber << 3) | 0, pTarget);
    return sub_0000000140A6BAE0((unsigned long long)nValue, pTarget);
}
