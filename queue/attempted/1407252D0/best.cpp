// protobuf 2.x WireFormatLite::WriteMessageNoVirtualToArray for one message type: a length-delimited tag
// (wire type 2) written with WriteTagToArray's inline fast paths, the message's cached size as a varint, then the
// message serialized into the array.
struct Message_1407252D0
{
    unsigned char pad00[0x14];
    int nCachedSize;                        // 0x14
};
unsigned char* sub_0000000140740650(const Message_1407252D0* pMessage, unsigned char* pTarget);   // 0x0000000140740650
unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);    // 0x0000000140A6B9B0 CodedOutputStream::WriteVarint32FallbackToArray

inline unsigned char* WriteTagToArray_1407252D0(unsigned int nValue, unsigned char* pTarget)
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

inline unsigned char* WriteVarint32ToArray_1407252D0(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < 0x80)
    {
        *pTarget = (unsigned char)nValue;
        return pTarget + 1;
    }
    return sub_0000000140A6B9B0(nValue, pTarget);
}

// 0x00000001407252D0
unsigned char* sub_00000001407252D0(int nFieldNumber, const Message_1407252D0* pMessage, unsigned char* pTarget)
{
    pTarget = WriteTagToArray_1407252D0((unsigned int)(nFieldNumber << 3) | 2, pTarget);
    pTarget = WriteVarint32ToArray_1407252D0(pMessage->nCachedSize, pTarget);
    return sub_0000000140740650(pMessage, pTarget);
}
