// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Cluster::Parse: reads on to the cluster's next block.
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

struct Cluster_14076F7C0;
long sub_000000014076F7C0(Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076F7C0
struct Block_14076FB90
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
};
struct BlockEntry_14076FB90
{
    virtual void Destroy(int nFlags);
    virtual const Block_14076FB90* GetBlock() const;
};
struct Segment_14076FB90
{
    IMkvReader* pReader;            // 0x00
};
struct Cluster_14076FB90
{
    Segment_14076FB90* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_14076FB90** pEntries;          // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C
};
long sub_000000014076FF00(Cluster_14076FB90* pThis, long long block_size, long long& pos, long& len);   // 0x000000014076FF00
long sub_00000001407700A0(Cluster_14076FB90* pThis, long long payload_size, long long& pos, long& len);   // 0x00000001407700A0

// 0x000000014076FB90
long sub_14076FB90(Cluster_14076FB90* pThis, long long& pos, long& len)
{
    long status = sub_000000014076F7C0(reinterpret_cast<Cluster_14076F7C0*>(pThis), pos, len);
    if (status < 0)
        return status;
    if (pThis->nPos < pThis->nElementStart || pThis->nTimecode < 0)
        return -1;
    const long long cluster_stop = (pThis->nElementSize < 0) ? -1 : pThis->nElementStart + pThis->nElementSize;
    if ((cluster_stop >= 0) && (pThis->nPos >= cluster_stop))
        return 1;
    IMkvReader* const pReader = pThis->pSegment->pReader;
    long long total, avail;
    status = pReader->Length(&total, &avail);
    if (status < 0)
        return status;
    if (total >= 0 && avail > total)
        return -2;
    pos = pThis->nPos;
    for (;;)
    {
        if ((cluster_stop >= 0) && (pos >= cluster_stop))
            break;
        if ((total >= 0) && (pos >= total))
        {
            if (pThis->nElementSize < 0)
                pThis->nElementSize = pos - pThis->nElementStart;
            break;
        }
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
            return -2;
        if ((id == 0x1F43B675) || (id == 0x1C53BB6B))
        {
            if (pThis->nElementSize < 0)
                pThis->nElementSize = pos - pThis->nElementStart;
            break;
        }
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
        if ((cluster_stop >= 0) && ((pos + len) > cluster_stop))
            return -2;
        if ((pos + len) > avail)
            return -3;
        const long long size = ReadUInt(pReader, pos, len);
        if (size < 0)
            return static_cast<long>(size);
        const long long unknown_size = (1LL << (7 * len)) - 1;
        if (size == unknown_size)
            return -2;
        pos += len;
        if ((cluster_stop >= 0) && (pos > cluster_stop))
            return -2;
        if (size == 0)
            continue;
        const long long block_stop = pos + size;
        if (cluster_stop >= 0)
        {
            if (block_stop > cluster_stop)
            {
                if (id == 0xA0 || id == 0xA3)
                    return -2;
                pos = cluster_stop;
                break;
            }
        }
        else if ((total >= 0) && (block_stop > total))
        {
            pThis->nElementSize = total - pThis->nElementStart;
            pos = total;
            break;
        }
        else if (block_stop > avail)
        {
            len = static_cast<long>(size);
            return -3;
        }
        if (id == 0xA0)
            return sub_00000001407700A0(pThis, size, pos, len);
        if (id == 0xA3)
            return sub_000000014076FF00(pThis, size, pos, len);
        pos += size;
        if (cluster_stop >= 0 && pos > cluster_stop)
            return -2;
    }
    if (pThis->nElementSize < 1)
        return -2;
    pThis->nPos = pos;
    if (cluster_stop >= 0 && pThis->nPos > cluster_stop)
        return -2;
    if (pThis->nEntriesCount > 0)
    {
        const long idx = pThis->nEntriesCount - 1;
        const BlockEntry_14076FB90* const pLast = pThis->pEntries[idx];
        if (pLast == nullptr)
            return -1;
        const Block_14076FB90* const pBlock = pLast->GetBlock();
        if (pBlock == nullptr)
            return -1;
        const long long start = pBlock->nStart;
        if ((total >= 0) && (start > total))
            return -1;
        const long long size = pBlock->nSize;
        const long long stop = start + size;
        if (cluster_stop >= 0 && stop > cluster_stop)
            return -2;
        if ((total >= 0) && (stop > total))
            return -1;
    }
    return 1;
}
