// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Cluster::ParseBlockGroup.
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
struct IReader_00000001407689C0;
int sub_00000001407689C0(IReader_00000001407689C0* pReader, long long nOffset, long long nSize, long long* pValue);   // 0x00000001407689C0

__forceinline long long GetUIntLength(IMkvReader* pReader, const long long& nPos, long& nLength)
{
    return sub_0000000140768700(reinterpret_cast<IMkvReader_140768700*>(pReader), nPos, nLength);
}
__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}
__forceinline long UnserializeInt(IMkvReader* pReader, long long nPos, long long nSize, long long& nValue)
{
    return sub_00000001407689C0(reinterpret_cast<IReader_00000001407689C0*>(pReader), nPos, nSize, &nValue);
}

struct Segment_1407700A0
{
    IMkvReader* pReader;            // 0x00
};
struct Cluster_1407700A0
{
    Segment_1407700A0* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    void** pEntries;          // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C
};
long sub_0000000140770900(Cluster_1407700A0* pThis, long long id, long long pos, long long size, long long discard_padding);   // 0x0000000140770900

// 0x00000001407700A0
long sub_1407700A0(Cluster_1407700A0* pThis, long long payload_size, long long& pos, long& len)
{
    const long long payload_start = pos;
    const long long payload_stop = pos + payload_size;
    IMkvReader* const pReader = pThis->pSegment->pReader;
    long long total, avail;
    long status = pReader->Length(&total, &avail);
    if (status < 0)
        return status;
    if ((total >= 0) && (payload_stop > total))
        return -2;
    if (payload_stop > avail)
    {
        len = static_cast<long>(payload_size);
        return -3;
    }
    long long discard_padding = 0;
    while (pos < payload_stop)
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
        if ((pos + len) > payload_stop)
            return -2;
        if ((pos + len) > avail)
            return -3;
        const long long id = ReadID(pReader, pos, len);
        if (id < 0)
            return static_cast<long>(id);
        if (id == 0)
            return -2;
        long long p = len;
        p += pos;
        pos = p;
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
        if ((pos + len) > payload_stop)
            return -2;
        if ((pos + len) > avail)
            return -3;
        const long long size = ReadUInt(pReader, pos, len);
        if (size < 0)
            return static_cast<long>(size);
        const long long unknown_size = (1LL << (7 * len)) - 1;
        pos += len;
        if (pos > payload_stop)
            return -2;
        if (size == 0)
            continue;
        if (size == unknown_size)
            return -2;
        if (id == 0x75A2)
        {
            status = UnserializeInt(pReader, pos, size, discard_padding);
            if (status < 0)
                return status;
        }
        if (id != 0xA1)
        {
            pos += size;
            if (pos > payload_stop)
                return -2;
            continue;
        }
        const long long block_stop = pos + size;
        if (block_stop > payload_stop)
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
        pos = block_stop;
        if (pos > payload_stop)
            return -2;
    }
    if (pos != payload_stop)
        return -2;
    status = sub_0000000140770900(pThis, 0xA0, payload_start, payload_size, discard_padding);
    if (status != 0)
        return status;
    pThis->nPos = payload_stop;
    return 0;
}
