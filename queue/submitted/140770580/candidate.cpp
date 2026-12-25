// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Cluster::HasBlockEntries: whether the cluster at off holds a block.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

class IMkvReader_140768700;
long long sub_0000000140768700(IMkvReader_140768700* pReader, long long nPosition, long& nLength);   // 0x0000000140768700
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0

__forceinline long long GetUIntLength(IMkvReader* pReader, const long long& nPos, long& nLength)
{
    return sub_0000000140768700(reinterpret_cast<IMkvReader_140768700*>(pReader), nPos, nLength);
}
__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}

struct Segment_140770580
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
};

// 0x0000000140770580
long sub_140770580(const Segment_140770580* pSegment, long long off, long long& pos, long& len)
{
    IMkvReader* const pReader = pSegment->pReader;
    long long total, avail;
    long status = pReader->Length(&total, &avail);
    if (status < 0)
        return status;
    const long long start = pSegment->nStart;
    pos = start + off;
    if ((total >= 0) && (pos >= total))
        return 0;
    const long long segment_stop = (pSegment->nSize < 0) ? -1 : start + pSegment->nSize;
    long long cluster_stop = -1;
    {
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
        if ((segment_stop >= 0) && ((pos + len) > segment_stop))
            return -2;
        if ((total >= 0) && ((pos + len) > total))
            return 0;
        if ((pos + len) > avail)
            return -3;
        const long long id = ReadID(pReader, pos, len);
        if (id < 0)
            return static_cast<long>(id);
        if (id != 0x1F43B675)
            return -1;
        pos += len;
        if ((pos + 1) > avail)
        {
            len = 1;
            return -3;
        }
        result = GetUIntLength(pReader, pos, len);
        if (result < 0)
            return static_cast<long>(result);
        if (result > 0)
            return -3;
        if ((segment_stop >= 0) && ((pos + len) > segment_stop))
            return -2;
        if ((total >= 0) && ((pos + len) > total))
            return 0;
        if ((pos + len) > avail)
            return -3;
        const long long size = ReadUInt(pReader, pos, len);
        if (size < 0)
            return static_cast<long>(size);
        if (size == 0)
            return 0;
        const long long unknown_size = (1LL << (7 * len)) - 1;
        pos += len;
        if (size != unknown_size)
        {
            cluster_stop = pos + size;
            if ((segment_stop >= 0) && (cluster_stop > segment_stop))
                return -2;
            if ((total >= 0) && (cluster_stop > total))
                return 0;
        }
    }
    for (;;)
    {
        if ((cluster_stop >= 0) && (pos >= cluster_stop))
            return 0;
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
        if ((cluster_stop >= 0) && ((pos + len) > cluster_stop))
            return -2;
        if ((pos + len) > avail)
            return -3;
        const long long id = ReadID(pReader, pos, len);
        if (id < 0)
            return static_cast<long>(id);
        if (id == 0x1F43B675)
            return 0;
        if (id == 0x1C53BB6B)
            return 0;
        pos += len;
        if ((cluster_stop >= 0) && (pos >= cluster_stop))
            return -2;
        if ((pos + 1) > avail)
        {
            len = 1;
            return -3;
        }
        result = GetUIntLength(pReader, pos, len);
        if (result < 0)
            return static_cast<long>(result);
        if (result > 0)
            return -3;
        if ((cluster_stop >= 0) && ((pos + len) > cluster_stop))
            return -2;
        if ((pos + len) > avail)
            return -3;
        const long long size = ReadUInt(pReader, pos, len);
        if (size < 0)
            return static_cast<long>(size);
        const long n = len;
        pos += len;
        if ((cluster_stop >= 0) && (pos > cluster_stop))
            return -2;
        if (size == 0)
            continue;
        const long long unknown_size = (1LL << (7 * n)) - 1;
        if (size == unknown_size)
            return -2;
        if ((cluster_stop >= 0) && ((pos + size) > cluster_stop))
            return -2;
        if (id == 0xA0)
            return 1;
        if (id == 0xA3)
            return 1;
        pos += size;
        if (cluster_stop >= 0 && pos > cluster_stop)
            return -2;
    }
}
