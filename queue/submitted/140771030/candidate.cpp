// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Block::Parse: a block's track, time and frames.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

// noalias (non-original): link-time code generation knew that this callee leaves the caller's locals and fields alone.
__declspec(noalias) long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
__forceinline void* Allocate(unsigned long long nSize)
{
    IAllocator* pAllocator = GetAllocator();
    if (nSize == 0)
        nSize = 1;
    return pAllocator->Alloc(nSize, 16);
}


// new (nothrow): answers nothing when the memory ran out.
__forceinline void* AllocateOrNull(unsigned long long nSize)
{
    void* const p = Allocate(nSize);
    if (!p)
        return nullptr;
    return p;
}
struct nothrow_t {};
static const nothrow_t nothrow;
__forceinline void* operator new[](unsigned long long nSize, const nothrow_t&) noexcept
{
    return AllocateOrNull(nSize);
}
struct Segment_140771030
{
    IMkvReader* pReader;            // 0x00
};
struct Cluster_140771030
{
    Segment_140771030* pSegment;    // 0x00
};
struct Frame_140771030
{
    long long pos;                  // 0x00
    long len;                       // 0x08
};
struct Block_140771030
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10
    short nTimecode;                // 0x18
    unsigned char nFlags;           // 0x1A
    Frame_140771030* pFrames;       // 0x20
    int nFrames;                    // 0x28
};

// libwebm's UnserializeInt: a big-endian signed number.
__forceinline long UnserializeInt(IMkvReader* pReader, long long pos, long long size, long long& result_ref)
{
    if (!pReader || pos < 0 || size < 1 || size > 8)
        return -2;
    signed char first_byte = 0;
    const long status = pReader->Read(pos, 1, reinterpret_cast<unsigned char*>(&first_byte));
    if (status < 0)
        return status;
    unsigned long long result = static_cast<unsigned long long>(first_byte);
    ++pos;
    for (long i = 1; i < size; ++i)
    {
        unsigned char b;
        const long status = pReader->Read(pos, 1, &b);
        if (status < 0)
            return status;
        result <<= 8;
        result |= b;
        ++pos;
    }
    result_ref = static_cast<long long>(result);
    return 0;
}

// 0x0000000140771030
long sub_140771030(Block_140771030* pThis, const Cluster_140771030* pCluster)
{
    if (pCluster == nullptr)
        return -1;
    if (pCluster->pSegment == nullptr)
        return -1;
    long long pos = pThis->nStart;
    const long long stop = pThis->nStart + pThis->nSize;
    long len;
    IMkvReader* const pReader = pCluster->pSegment->pReader;
    pThis->nTrack = ReadUInt(pReader, pos, len);
    if (pThis->nTrack <= 0)
        return -2;
    if ((pos + len) > stop)
        return -2;
    pos += len;
    if ((stop - pos) < 2)
        return -2;
    long status;
    long long value;
    status = UnserializeInt(pReader, pos, 2, value);
    if (status)
        return -2;
    if (value < -32768)
        return -2;
    if (value > 32767)
        return -2;
    pThis->nTimecode = static_cast<short>(value);
    pos += 2;
    if ((stop - pos) <= 0)
        return -2;
    status = pReader->Read(pos, 1, &pThis->nFlags);
    if (status)
        return -2;
    const int lacing = int(pThis->nFlags & 0x06) >> 1;
    ++pos;
    if (lacing == 0)
    {
        if (pos > stop)
            return -2;
        pThis->nFrames = 1;
        pThis->pFrames = new (nothrow) Frame_140771030[pThis->nFrames];
        if (pThis->pFrames == nullptr)
            return -1;
        Frame_140771030& f = pThis->pFrames[0];
        f.pos = pos;
        const long long frame_size = stop - pos;
        if (frame_size > 0x7FFFFFFF || frame_size <= 0)
            return -2;
        f.len = static_cast<long>(frame_size);
        return 0;
    }
    if (pos >= stop)
        return -2;
    unsigned char biased_count;
    status = pReader->Read(pos, 1, &biased_count);
    if (status)
        return -2;
    ++pos;
    if (pos > stop)
        return -2;
    pThis->nFrames = int(biased_count) + 1;
    pThis->pFrames = new (nothrow) Frame_140771030[pThis->nFrames];
    if (pThis->pFrames == nullptr)
        return -1;
    if (lacing == 1)
    {
        Frame_140771030* pf = pThis->pFrames;
        Frame_140771030* const pf_end = pf + pThis->nFrames;
        long long size = 0;
        int frame_count = pThis->nFrames;
        while (frame_count > 1)
        {
            long frame_size = 0;
            for (;;)
            {
                unsigned char val;
                if (pos >= stop)
                    return -2;
                status = pReader->Read(pos, 1, &val);
                if (status)
                    return -2;
                ++pos;
                frame_size += val;
                if (val < 255)
                    break;
            }
            Frame_140771030& f = *pf++;
            if (pf >= pf_end)
                return -2;
            f.pos = 0;
            if (frame_size <= 0)
                return -2;
            f.len = frame_size;
            size += frame_size;
            --frame_count;
        }
        if (pf >= pf_end || pos > stop)
            return -2;
        {
            Frame_140771030& f = *pf++;
            if (pf != pf_end)
                return -2;
            f.pos = 0;
            const long long total_size = stop - pos;
            if (total_size < size)
                return -2;
            const long long frame_size = total_size - size;
            if (frame_size > 0x7FFFFFFF || frame_size <= 0)
                return -2;
            f.len = static_cast<long>(frame_size);
        }
        pf = pThis->pFrames;
        while (pf != pf_end)
        {
            Frame_140771030& f = *pf++;
            if ((pos + f.len) > stop)
                return -2;
            f.pos = pos;
            pos += f.len;
        }
        if (pos != stop)
            return -2;
    }
    else if (lacing == 2)
    {
        if (pos >= stop)
            return -2;
        const long long total_size = stop - pos;
        if ((total_size % pThis->nFrames) != 0)
            return -2;
        const long long frame_size = total_size / pThis->nFrames;
        if (frame_size > 0x7FFFFFFF || frame_size <= 0)
            return -2;
        Frame_140771030* pf = pThis->pFrames;
        Frame_140771030* const pf_end = pf + pThis->nFrames;
        while (pf != pf_end)
        {
            if ((pos + frame_size) > stop)
                return -2;
            Frame_140771030& f = *pf++;
            f.pos = pos;
            f.len = static_cast<long>(frame_size);
            pos += frame_size;
        }
        if (pos != stop)
            return -2;
    }
    else
    {
        if (pos >= stop)
            return -2;
        long long size = 0;
        int frame_count = pThis->nFrames;
        long long frame_size = ReadUInt(pReader, pos, len);
        if (frame_size <= 0)
            return -2;
        if (frame_size > 0x7FFFFFFF)
            return -2;
        if ((pos + len) > stop)
            return -2;
        pos += len;
        if ((pos + frame_size) > stop)
            return -2;
        Frame_140771030* pf = pThis->pFrames;
        Frame_140771030* const pf_end = pf + pThis->nFrames;
        {
            Frame_140771030& curr = *pf;
            curr.pos = 0;
            curr.len = static_cast<long>(frame_size);
            size += curr.len;
        }
        --frame_count;
        while (frame_count > 1)
        {
            if (pos >= stop)
                return -2;
            if (pf >= pf_end)
                return -2;
            const Frame_140771030& prev = *pf++;
            if (prev.len != frame_size)
                return -2;
            if (pf >= pf_end)
                return -2;
            Frame_140771030& curr = *pf;
            curr.pos = 0;
            const long long delta_size_ = ReadUInt(pReader, pos, len);
            if (delta_size_ < 0)
                return -2;
            if ((pos + len) > stop)
                return -2;
            pos += len;
            if (pos > stop)
                return -2;
            const long exp = 7 * len - 1;
            const long long bias = (1LL << exp) - 1LL;
            const long long delta_size = delta_size_ - bias;
            frame_size += delta_size;
            if (frame_size <= 0)
                return -2;
            if (frame_size > 0x7FFFFFFF)
                return -2;
            curr.len = static_cast<long>(frame_size);
            if (size > 0x7FFFFFFFFFFFFFFFLL - curr.len)
                return -2;
            size += curr.len;
            --frame_count;
        }
        if (frame_count > 0)
        {
            if (pos > stop)
                return -2;
            if (pf >= pf_end)
                return -2;
            const Frame_140771030& prev = *pf++;
            if (prev.len != frame_size)
                return -2;
            if (pf >= pf_end)
                return -2;
            Frame_140771030& curr = *pf++;
            if (pf != pf_end)
                return -2;
            curr.pos = 0;
            const long long total_size = stop - pos;
            if (total_size < size)
                return -2;
            frame_size = total_size - size;
            if (frame_size > 0x7FFFFFFF || frame_size <= 0)
                return -2;
            curr.len = static_cast<long>(frame_size);
        }
        pf = pThis->pFrames;
        while (pf != pf_end)
        {
            Frame_140771030& f = *pf++;
            if ((pos + f.len) > stop)
                return -2;
            f.pos = pos;
            pos += f.len;
        }
        if (pos != stop)
            return -2;
    }
    return 0;
}
