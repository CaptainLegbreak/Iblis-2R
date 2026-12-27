// libwebm (BSD-style licence, (c) The WebM project authors): mkvparser::Cluster::Parse, which reads the next block of a
// cluster, or finds the cluster's end when there is no other block.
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

static inline long long GetUIntLength(IMkvReader* pReader, long long pos, long& len)
{
    return sub_0000000140768700(reinterpret_cast<IMkvReader_140768700*>(pReader), pos, len);
}
static inline long long ReadID(IMkvReader* pReader, long long pos, long& len)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), pos, reinterpret_cast<int*>(&len));
}

const long E_PARSE_FAILED = -1;
const long E_FILE_FORMAT_INVALID = -2;
const long E_BUFFER_NOT_FULL = -3;
const long long kMkvCluster = 0x1F43B675;
const long long kMkvCues = 0x1C53BB6B;
const long long kMkvBlockGroup = 0xA0;
const long long kMkvSimpleBlock = 0xA3;

struct Block_14076FB90
{
    long long m_start;                  // 0x00
    long long m_size;                   // 0x08
};

class BlockEntry_14076FB90
{
public:
    virtual ~BlockEntry_14076FB90();
    virtual const Block_14076FB90* GetBlock() const = 0;
};

struct Segment_14076FF00
{
    IMkvReader* pReader;                // 0x00
};

struct Cluster_14076FF00
{
    Segment_14076FF00* pSegment;        // 0x00
    long long nElementStart;            // 0x08
    long nIndex;                        // 0x10
    long long nPos;                     // 0x18
    long long nElementSize;             // 0x20
    long long nTimecode;                // 0x28
    void** pEntries;                    // 0x30
    long nEntriesSize;                  // 0x38
    long nEntriesCount;                 // 0x3C
};

struct Cluster_14076F7C0;
long sub_000000014076F7C0(Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076F7C0
long sub_14076FF00(Cluster_14076FF00* pThis, long long block_size, long long& pos, long& len);   // 0x000000014076FF00
long sub_00000001407700A0(Cluster_14076FF00* pThis, long long payload_size, long long& pos, long& len);   // 0x00000001407700A0

// 0x000000014076FB90
long sub_000000014076FB90(Cluster_14076FF00* pThis, long long& pos, long& len)
{
    long status = sub_000000014076F7C0(reinterpret_cast<Cluster_14076F7C0*>(pThis), pos, len);
    if (status < 0)
        return status;

    if (pThis->nPos < pThis->nElementStart || pThis->nTimecode < 0)
        return E_PARSE_FAILED;

    const long long cluster_stop = (pThis->nElementSize < 0) ? -1 : pThis->nElementStart + pThis->nElementSize;

    if ((cluster_stop >= 0) && (pThis->nPos >= cluster_stop))
        return 1;  // nothing else to do

    IMkvReader* const pReader = pThis->pSegment->pReader;
    long long total, avail;
    status = pReader->Length(&total, &avail);
    if (status < 0)  // error
        return status;

    if (total >= 0 && avail > total)
        return E_FILE_FORMAT_INVALID;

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

        // Parse ID
        if ((pos + 1) > avail)
        {
            len = 1;
            return E_BUFFER_NOT_FULL;
        }

        long long result = GetUIntLength(pReader, pos, len);
        if (result < 0)  // error
            return static_cast<long>(result);
        if (result > 0)
            return E_BUFFER_NOT_FULL;

        if ((cluster_stop >= 0) && ((pos + len) > cluster_stop))
            return E_FILE_FORMAT_INVALID;
        if ((pos + len) > avail)
            return E_BUFFER_NOT_FULL;

        const long long id = ReadID(pReader, pos, len);
        if (id < 0)
            return E_FILE_FORMAT_INVALID;

        // These ids can only follow the cluster, so they end it
        if ((id == kMkvCluster) || (id == kMkvCues))
        {
            if (pThis->nElementSize < 0)
                pThis->nElementSize = pos - pThis->nElementStart;
            break;
        }

        pos += len;  // consume ID field

        // Parse Size
        if ((pos + 1) > avail)
        {
            len = 1;
            return E_BUFFER_NOT_FULL;
        }

        result = GetUIntLength(pReader, pos, len);
        if (result < 0)  // error
            return static_cast<long>(result);
        if (result > 0)
            return E_BUFFER_NOT_FULL;

        if ((cluster_stop >= 0) && ((pos + len) > cluster_stop))
            return E_FILE_FORMAT_INVALID;
        if ((pos + len) > avail)
            return E_BUFFER_NOT_FULL;

        const long long size = ReadUInt(pReader, pos, len);
        if (size < 0)  // error
            return static_cast<long>(size);

        const long long unknown_size = (1LL << (7 * len)) - 1;
        if (size == unknown_size)
            return E_FILE_FORMAT_INVALID;

        pos += len;  // consume size field

        if ((cluster_stop >= 0) && (pos > cluster_stop))
            return E_FILE_FORMAT_INVALID;

        if (size == 0)
            continue;

        const long long block_stop = pos + size;

        if (cluster_stop >= 0)
        {
            if (block_stop > cluster_stop)
            {
                if ((id == kMkvBlockGroup) || (id == kMkvSimpleBlock))
                    return E_FILE_FORMAT_INVALID;
                pos = cluster_stop;
                break;
            }
        }
        else if ((total >= 0) && (block_stop > total))
        {
            const long long element_size = total - pThis->nElementStart;
            pos = total;
            pThis->nElementSize = element_size;
            break;
        }
        else if (block_stop > avail)
        {
            len = static_cast<long>(size);
            return E_BUFFER_NOT_FULL;
        }

        if (id == kMkvBlockGroup)
            return sub_00000001407700A0(pThis, size, pos, len);

        if (id == kMkvSimpleBlock)
            return sub_14076FF00(pThis, size, pos, len);

        pos += size;  // consume payload

        if ((cluster_stop >= 0) && (pos > cluster_stop))
            return E_FILE_FORMAT_INVALID;
    }

    if (pThis->nElementSize < 1)
        return E_FILE_FORMAT_INVALID;

    pThis->nPos = pos;
    if ((cluster_stop >= 0) && (pThis->nPos > cluster_stop))
        return E_FILE_FORMAT_INVALID;

    if (pThis->nEntriesCount > 0)
    {
        const long idx = pThis->nEntriesCount - 1;

        const BlockEntry_14076FB90* const pLast = static_cast<BlockEntry_14076FB90*>(pThis->pEntries[idx]);
        if (pLast == nullptr)
            return E_PARSE_FAILED;

        const Block_14076FB90* const pBlock = pLast->GetBlock();
        if (pBlock == nullptr)
            return E_PARSE_FAILED;

        const long long start = pBlock->m_start;
        if ((total >= 0) && (start > total))
            return E_PARSE_FAILED;  // the stream is cut short

        const long long size = pBlock->m_size;
        const long long stop = start + size;
        if ((cluster_stop >= 0) && (stop > cluster_stop))
            return E_FILE_FORMAT_INVALID;
        if ((total >= 0) && (stop > total))
            return E_PARSE_FAILED;
    }

    return 1;  // no more entries
}
