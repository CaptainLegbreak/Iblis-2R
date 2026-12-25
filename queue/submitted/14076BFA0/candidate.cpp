class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
struct Stream_140768890;
int sub_0000000140768890(Stream_140768890* pStream, long long nOffset, unsigned long long nSize, double* pValue);   // 0x0000000140768890
long sub_0000000140768AA0(IMkvReader* pReader, long long nPos, long long nSize, char*& pText);   // 0x0000000140768AA0

__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}
__forceinline long long UnserializeUInt(IMkvReader* pReader, long long nPos, long long nSize)
{
    return sub_00000001407687F0(reinterpret_cast<Reader_1407687F0*>(pReader), nPos, nSize);
}
__forceinline long UnserializeFloat(IMkvReader* pReader, long long nPos, long long nSize, double& fValue)
{
    return sub_0000000140768890(reinterpret_cast<Stream_140768890*>(pReader), nPos, nSize, &fValue);
}
__forceinline long UnserializeString(IMkvReader* pReader, long long nPos, long long nSize, char*& pText)
{
    return sub_0000000140768AA0(pReader, nPos, nSize, pText);
}
// libwebm's ParseElementHeader: reads an element's id and size at nPos and moves nPos to its data.
__forceinline long ParseElementHeader(IMkvReader* pReader, long long& nPos, long long nStop, long long& nId, long long& nSize)
{
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    long nLength;
    nId = ReadID(pReader, nPos, nLength);
    if (nId < 0)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    nSize = ReadUInt(pReader, nPos, nLength);
    if (nSize < 0 || nLength < 1 || nLength > 8)
        return -2;
    nPos += nLength;
    if (static_cast<unsigned long long>(nPos) > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}

struct Segment_14076BFA0
{
    IMkvReader* pReader;            // 0x00
};
// libwebm's SegmentInfo.
struct SegmentInfo_14076BFA0
{
    Segment_14076BFA0* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    char aPad18[0x10];
    long long nTimecodeScale;       // 0x28
    double fDuration;               // 0x30
    char* pMuxingApp;               // 0x38
    char* pWritingApp;              // 0x40
    char* pTitle;                   // 0x48

    long Parse();
};

// Reads the segment's info elements.
// 0x000000014076BFA0
long SegmentInfo_14076BFA0::Parse()
{
    IMkvReader* const pReader = pSegment->pReader;
    long long nPos = nStart;
    const long long nStop = nStart + nSize;
    nTimecodeScale = 1000000;
    fDuration = -1;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x2AD7B1)
        {
            nTimecodeScale = UnserializeUInt(pReader, nPos, nElementSize);
            if (nTimecodeScale <= 0)
                return -2;
        }
        else if (nId == 0x4489)
        {
            nStatus = UnserializeFloat(pReader, nPos, nElementSize, fDuration);
            if (nStatus < 0)
                return nStatus;
            if (fDuration < 0)
                return -2;
        }
        else if (nId == 0x4D80)
        {
            nStatus = UnserializeString(pReader, nPos, nElementSize, pMuxingApp);
            if (nStatus)
                return nStatus;
        }
        else if (nId == 0x5741)
        {
            nStatus = UnserializeString(pReader, nPos, nElementSize, pWritingApp);
            if (nStatus)
                return nStatus;
        }
        else if (nId == 0x7BA9)
        {
            nStatus = UnserializeString(pReader, nPos, nElementSize, pTitle);
            if (nStatus)
                return nStatus;
        }
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    const double fLength = fDuration * nTimecodeScale;
    if (fLength > static_cast<double>(0x7FFFFFFFFFFFFFFFLL))
        return -2;
    if (nPos != nStop)
        return -2;
    return 0;
}
