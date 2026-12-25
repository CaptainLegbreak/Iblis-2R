// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Cluster::ParseSimpleBlock.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

class IMkvReader_140768700;
long long sub_0000000140768700(IMkvReader_140768700* pReader, long long nPosition, long& nLength);   // 0x0000000140768700
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0

__forceinline long long GetUIntLength(IMkvReader* pReader, const long long& nPos, long& nLength)
{
    return sub_0000000140768700(reinterpret_cast<IMkvReader_140768700*>(pReader), nPos, nLength);
}

struct Segment_14076FF00
{
    IMkvReader* pReader;            // 0x00
};
struct Cluster_14076FF00
{
    Segment_14076FF00* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    void** pEntries;          // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C
};
long sub_0000000140770900(Cluster_14076FF00* pThis, long long id, long long pos, long long size, long long discard_padding);   // 0x0000000140770900

// 0x000000014076FF00
long sub_14076FF00(Cluster_14076FF00* pThis, long long block_size, long long& pos, long& len)
{
    const long long block_start = pos;
    const long long block_stop = pos + block_size;
    IMkvReader* const pReader = pThis->pSegment->pReader;
    long long total, avail;
    long status = pReader->Length(&total, &avail);
    if (status < 0)
        return status;
    if ((pos + 1) > avail)
    {
        len = 1;
        return -3;
    }
    long long result = GetUIntLength(pReader, pos, len);
    if (result < 0)
        return static_cast<long>(result);
    if (result > 0)
        return -3;
    if ((pos + len) > block_stop)
        return -2;
    if ((pos + len) > avail)
        return -3;
    const long long track = ReadUInt(pReader, pos, len);
    if (track < 0)
        return static_cast<long>(track);
    if (track == 0)
        return -2;
    pos += len;
    if ((pos + 2) > block_stop)
        return -2;
    if ((pos + 2) > avail)
    {
        len = 2;
        return -3;
    }
    pos += 2;
    if ((pos + 1) > block_stop)
        return -2;
    if ((pos + 1) > avail)
    {
        len = 1;
        return -3;
    }
    unsigned char flags;
    status = pReader->Read(pos, 1, &flags);
    if (status < 0)
    {
        len = 1;
        return status;
    }
    ++pos;
    if (pos >= block_stop)
        return -2;
    const int lacing = int(flags & 0x06) >> 1;
    if ((lacing != 0) && (block_stop > avail))
    {
        len = static_cast<long>(block_stop - pos);
        return -3;
    }
    status = sub_0000000140770900(pThis, 0xA3, block_start, block_size, 0);
    if (status != 0)
        return status;
    pThis->nPos = block_stop;
    return 0;
}
