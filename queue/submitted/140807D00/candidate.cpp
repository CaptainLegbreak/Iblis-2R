// Moves a read position within a buffer of known size: origin 1 is relative to the current position, anything else
// absolute. Past the end it clamps to the end and fails.

struct sub_0000000140807D00_Stream
{
    char _unk0x00[0x10];
    unsigned int nSize;                              // +0x10
    unsigned int nPosition;                          // +0x14
};

// 0x0000000140807D00
bool sub_0000000140807D00(sub_0000000140807D00_Stream* pStream, long long nOffset, int nOrigin)
{
    if (nOrigin == 1)
        nOffset += pStream->nPosition;
    if (nOffset <= pStream->nSize)
    {
        pStream->nPosition = (unsigned int)nOffset;
        return true;
    }
    pStream->nPosition = pStream->nSize;
    return false;
}
