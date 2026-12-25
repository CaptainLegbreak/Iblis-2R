class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
struct IReader_00000001407689C0;
int sub_00000001407689C0(IReader_00000001407689C0* pReader, long long nOffset, long long nSize, long long* pValue);   // 0x00000001407689C0
long sub_0000000140768AA0(IMkvReader* pReader, long long nPos, long long nSize, char*& pText);   // 0x0000000140768AA0

__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}
__forceinline long long UnserializeUInt(IMkvReader* pReader, long long nPos, long long nSize)
{
    return sub_00000001407687F0(reinterpret_cast<Reader_1407687F0*>(pReader), nPos, nSize);
}
__forceinline long UnserializeInt(IMkvReader* pReader, long long nPos, long long nSize, long long& nValue)
{
    return sub_00000001407689C0(reinterpret_cast<IReader_00000001407689C0*>(pReader), nPos, nSize, &nValue);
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

// libwebm's Atom: one chapter.
struct Atom_14076B6B0
{
    char* pStringUid;               // 0x00
    unsigned long long nUid;        // 0x08
    long long nStartTimecode;       // 0x10
    long long nStopTimecode;        // 0x18

    long ParseDisplay(IMkvReader* pReader, long long nPos, long long nSize);   // 0x000000014076B860
    long Parse(IMkvReader* pReader, long long nPos, long long nSize);
};

// Reads a chapter's elements.
// 0x000000014076B6B0
long Atom_14076B6B0::Parse(IMkvReader* pReader, long long nPos, long long nSize)
{
    const long long nStop = nPos + nSize;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nElementSize == 0)
            continue;
        if (nId == 0x80)
        {
            nStatus = ParseDisplay(pReader, nPos, nElementSize);
            if (nStatus < 0)
                return nStatus;
        }
        else if (nId == 0x5654)
        {
            nStatus = UnserializeString(pReader, nPos, nElementSize, pStringUid);
            if (nStatus < 0)
                return nStatus;
        }
        else if (nId == 0x73C4)
        {
            long long nValue;
            nStatus = UnserializeInt(pReader, nPos, nElementSize, nValue);
            if (nStatus < 0)
                return nStatus;
            nUid = static_cast<unsigned long long>(nValue);
        }
        else if (nId == 0x91)
        {
            const long long nValue = UnserializeUInt(pReader, nPos, nElementSize);
            if (nValue < 0)
                return static_cast<long>(nValue);
            nStartTimecode = nValue;
        }
        else if (nId == 0x92)
        {
            const long long nValue = UnserializeUInt(pReader, nPos, nElementSize);
            if (nValue < 0)
                return static_cast<long>(nValue);
            nStopTimecode = nValue;
        }
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    return 0;
}
