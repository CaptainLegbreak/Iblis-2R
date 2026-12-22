// libwebm (BSD-style licence, (c) The WebM project authors): mkvparser::Cluster::Load, which reads a cluster's
// header and its timecode, stopping at the first block.
namespace mkvparser
{
class IMkvReader
{
public:
    virtual int Read(long long pos, long len, unsigned char* buf) = 0;
    virtual int Length(long long* total, long long* available) = 0;
protected:
    virtual ~IMkvReader() {}
};
long long ReadUInt(IMkvReader* pReader, long long pos, long& len);   // 0x00000001407D9600
}
using mkvparser::IMkvReader;

class IMkvReader_1407D9820;
long long sub_00000001407D9820(IMkvReader_1407D9820* pReader, long long nPosition, long& nLength);   // 0x00000001407D9820
struct Stream_1407D9720;
long long sub_00000001407D9720(Stream_1407D9720* p, long long offset, long& len);   // 0x00000001407D9720
// iblis: differs libwebm's ReadID takes long& len; the verified source spells it int* (same ABI)
struct Reader_1407D9910;
long long sub_00000001407D9910(Reader_1407D9910* pReader, long long nOffset, long long nBytes);   // 0x00000001407D9910

static inline long long GetUIntLength(IMkvReader* pReader, const long long& pos, long& len)
{
    return sub_00000001407D9820((IMkvReader_1407D9820*)pReader, pos, len);
}
static inline long long ReadID(IMkvReader* pReader, long long pos, long& len)
{
    return sub_00000001407D9720((Stream_1407D9720*)pReader, pos, len);
}
static inline long long UnserializeUInt(IMkvReader* pReader, long long pos, long long size)
{
    return sub_00000001407D9910((Reader_1407D9910*)pReader, pos, size);
}

const long E_PARSE_FAILED = -1;
const long E_FILE_FORMAT_INVALID = -2;
const long E_BUFFER_NOT_FULL = -3;
const long long kMkvCluster = 0x1F43B675;
const long long kMkvCues = 0x1C53BB6B;
const long long kMkvTimecode = 0xE7;
const long long kMkvBlockGroup = 0xA0;
const long long kMkvSimpleBlock = 0xA3;

struct Segment_1407E08E0
{
    IMkvReader* m_pReader;                  // 0x00
};

struct Cluster_1407E08E0
{
    Segment_1407E08E0* m_pSegment;          // 0x00
    long long m_element_start;              // 0x08
    long m_index;                           // 0x10
    long long m_pos;                        // 0x18
    long long m_element_size;               // 0x20
    long long m_timecode;                   // 0x28
};

// 0x00000001407E08E0
long sub_00000001407E08E0(Cluster_1407E08E0* pThis, long long& pos, long& len)
{
    if (pThis->m_pSegment == nullptr)
        return E_PARSE_FAILED;

    if (pThis->m_timecode >= 0)  // at least partially loaded
        return 0;

    if (pThis->m_pos != pThis->m_element_start || pThis->m_element_size >= 0)
        return E_PARSE_FAILED;

    IMkvReader* const pReader = pThis->m_pSegment->m_pReader;
    long long total, avail;
    const int status = pReader->Length(&total, &avail);

    if (status < 0)  // error
        return status;

    if (total >= 0 && (avail > total || pThis->m_pos > total))
        return E_FILE_FORMAT_INVALID;

    pos = pThis->m_pos;

    long long cluster_size = -1;

    if ((pos + 1) > avail)
    {
        len = 1;
        return E_BUFFER_NOT_FULL;
    }

    long long result = GetUIntLength(pReader, pos, len);

    if (result < 0)  // error or underflow
        return static_cast<long>(result);

    if (result > 0)
        return E_BUFFER_NOT_FULL;

    if ((pos + len) > avail)
        return E_BUFFER_NOT_FULL;

    const long long id_ = ReadID(pReader, pos, len);

    if (id_ < 0)  // error
        return static_cast<long>(id_);

    if (id_ != kMkvCluster)
        return E_FILE_FORMAT_INVALID;

    pos += len;  // consume id

    // read cluster size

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

    if ((pos + len) > avail)
        return E_BUFFER_NOT_FULL;

    const long long size = mkvparser::ReadUInt(pReader, pos, len);

    if (size < 0)  // error
        return static_cast<long>(cluster_size);

    if (size == 0)
        return E_FILE_FORMAT_INVALID;

    const long long unknown_size = (1LL << (7 * len)) - 1;

    pos += len;  // consume length of size of element

    if (size != unknown_size)
        cluster_size = size;

    // pos points to start of payload
    long long timecode = -1;
    long long new_pos = -1;
    bool bBlock = false;

    long long cluster_stop = (cluster_size < 0) ? -1 : pos + cluster_size;

    for (;;)
    {
        if ((cluster_stop >= 0) && (pos >= cluster_stop))
            break;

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

        if (id < 0)  // error
            return static_cast<long>(id);

        if (id == 0)
            return E_FILE_FORMAT_INVALID;

        if (id == kMkvCluster)
            break;

        if (id == kMkvCues)
            break;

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

        const long long size = mkvparser::ReadUInt(pReader, pos, len);

        if (size < 0)  // error
            return static_cast<long>(size);

        const long long unknown_size = (1LL << (7 * len)) - 1;

        if (size == unknown_size)
            return E_FILE_FORMAT_INVALID;

        pos += len;  // consume size field

        if ((cluster_stop >= 0) && (pos > cluster_stop))
            return E_FILE_FORMAT_INVALID;

        // pos now points to start of payload

        if (size == 0)
            continue;

        const long long payload_pos = pos;
        const long long payload_stop = payload_pos + size;

        if ((cluster_stop >= 0) && (payload_stop > cluster_stop))
            return E_FILE_FORMAT_INVALID;

        if (id == kMkvTimecode)
        {
            len = static_cast<long>(size);

            if (payload_stop > avail)
                return E_BUFFER_NOT_FULL;

            timecode = UnserializeUInt(pReader, payload_pos, size);

            if (timecode < 0)  // error (or underflow)
                return static_cast<long>(timecode);

            new_pos = pos + size;

            if (bBlock)
                break;
        }
        else if (id == kMkvBlockGroup)
        {
            bBlock = true;
            break;
        }
        else if (id == kMkvSimpleBlock)
        {
            bBlock = true;
            break;
        }

        pos += size;  // consume payload
        if (cluster_stop >= 0 && pos > cluster_stop)
            return E_FILE_FORMAT_INVALID;
    }

    if (cluster_stop >= 0 && pos > cluster_stop)
        return E_FILE_FORMAT_INVALID;

    if (timecode < 0)  // no timecode found
        return E_FILE_FORMAT_INVALID;

    if (!bBlock)
        return E_FILE_FORMAT_INVALID;

    pThis->m_pos = new_pos;  // designates position just beyond timecode payload
    pThis->m_timecode = timecode;  // m_timecode >= 0 means we're partially loaded

    if (cluster_size >= 0)
        pThis->m_element_size = cluster_stop - pThis->m_element_start;

    return 0;
}
