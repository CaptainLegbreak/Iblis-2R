// Writes a protobuf varint field: the tag (field number << 3, wire type 0) and then the value, both as varints.

unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0 (protobuf 2.6 CodedOutputStream::WriteVarint32FallbackToArray)

inline unsigned char* WriteTagToArray_140719C70(unsigned int nValue, unsigned char* pTarget)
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
    else
    {
        return sub_0000000140A6B9B0(nValue, pTarget);
    }
}

inline unsigned char* WriteVarint32ToArray_140719C70(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < 0x80)
    {
        *pTarget = static_cast<unsigned char>(nValue);
        return pTarget + 1;
    }
    else
    {
        return sub_0000000140A6B9B0(nValue, pTarget);
    }
}

// 0x0000000140719C70
unsigned char* sub_0000000140719C70(int nFieldNumber, unsigned int nValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray_140719C70(static_cast<unsigned int>(nFieldNumber << 3), pTarget);
    return WriteVarint32ToArray_140719C70(nValue, pTarget);
}
