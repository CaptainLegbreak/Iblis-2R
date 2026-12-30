struct Source_141321F90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned int nSize);
    virtual void Release(void* pItem);
};
// static (non-original): link-time code generation knew that no pointer reaches these globals. The setters at the end of
// the file only keep the compiler from taking them for constants.
static Source_141321F90* g_0000000141D21388;   // 0x0000000141D21388

// zlib 1.2.11
typedef void* (*alloc_func)(void* opaque, unsigned int items, unsigned int size);
typedef void (*free_func)(void* opaque, void* address);

struct inflate_state;


struct z_stream_s
{
    const unsigned char* next_in;    // 0x00
    unsigned int avail_in;           // 0x08
    unsigned long total_in;          // 0x0C
    unsigned char* next_out;         // 0x10
    unsigned int avail_out;          // 0x18
    unsigned long total_out;         // 0x1C
    const char* msg;                 // 0x20
    inflate_state* state;            // 0x28
    alloc_func zalloc;               // 0x30
    free_func zfree;                 // 0x38
    void* opaque;                    // 0x40
    int data_type;                   // 0x48
    unsigned long adler;             // 0x4C
    unsigned long reserved;          // 0x50
};

enum inflate_mode { HEAD = 16180, SYNC = 16211 };

struct inflate_state
{
    z_stream_s* strm;                // 0x00
    inflate_mode mode;               // 0x08
    int last;                        // 0x0C
    int wrap;                        // 0x10
    int havedict;                    // 0x14
    int flags;                       // 0x18
    unsigned int dmax;               // 0x1C
    unsigned long check;             // 0x20
    unsigned long total;             // 0x24
    void* head;                      // 0x28
    unsigned int wbits;              // 0x30
    unsigned int wsize;              // 0x34
    unsigned int whave;              // 0x38
    unsigned int wnext;              // 0x3C
    unsigned char* window;           // 0x40
    char unk0x48[0x1BF0 - 0x48];
};

static inline int inflateStateCheck(z_stream_s* strm)
{
    inflate_state* state;
    if (strm == 0 || strm->zalloc == 0 || strm->zfree == 0)
        return 1;
    state = strm->state;
    if (state == 0 || state->strm != strm || state->mode < HEAD || state->mode > SYNC)
        return 1;
    return 0;
}

int sub_0000000140B5D4C0(z_stream_s* strm, int windowBits);   // 0x0000000140B5D4C0
extern "C" int inflate(z_stream_s* strm, int flush);   // 0x0000000140B5D730

static __forceinline int inflateEnd(z_stream_s* strm)
{
    inflate_state* state;
    if (inflateStateCheck(strm))
        return -2;
    state = strm->state;
    if (state->window != 0)
        strm->zfree(strm->opaque, state->window);
    strm->zfree(strm->opaque, strm->state);
    strm->state = 0;
    return 0;
}
static inline int uncompress2(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long* sourceLen)
{
    z_stream_s stream;
    int err;
    const unsigned int max = (unsigned int)-1;
    unsigned long len, left;
    unsigned char buf[1];

    len = *sourceLen;
    if (*destLen)
    {
        left = *destLen;
        *destLen = 0;
    }
    else
    {
        left = 1;
        dest = buf;
    }
    stream.next_in = source;
    stream.avail_in = 0;
    stream.zalloc = 0;
    stream.zfree = 0;
    stream.opaque = 0;
    err = sub_0000000140B5D4C0(&stream, 15);
    if (err != 0)
        return err;
    stream.next_out = dest;
    stream.avail_out = 0;
    do
    {
        if (stream.avail_out == 0)
        {
            stream.avail_out = left > (unsigned long)max ? max : (unsigned int)left;
            left -= stream.avail_out;
        }
        if (stream.avail_in == 0)
        {
            stream.avail_in = len > (unsigned long)max ? max : (unsigned int)len;
            len -= stream.avail_in;
        }
        err = inflate(&stream, 0);
    } while (err == 0);
    *sourceLen -= len + stream.avail_in;
    if (dest != buf)
        *destLen = stream.total_out;
    else if (stream.total_out && err == -5)
        left = 1;
    inflateEnd(&stream);
    return err == 1 ? 0 : err == 2 ? -3 : err == -5 && left + stream.avail_out ? -3 : err;
}
static inline int uncompress(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long sourceLen)
{
    return uncompress2(dest, destLen, source, &sourceLen);
}

// Unpacks a core into memory of its own.
// 0x0000000141321DD0
bool sub_0000000141321DD0(void** ppCore, unsigned int* pSize, const void* pPacked, int nPackedSize)
{
    void* pCore = g_0000000141D21388->Allocate(*pSize);
    if (!pCore)
        return false;
    unsigned long nSize = *pSize;
    if (uncompress(static_cast<unsigned char*>(pCore), &nSize, static_cast<const unsigned char*>(pPacked), nPackedSize) != 0)
    {
        g_0000000141D21388->Release(pCore);
        return false;
    }
    *pSize = nSize;
    *ppCore = pCore;
    return true;
}

void SetOnly_g_0000000141D21388(Source_141321F90* value) { g_0000000141D21388 = value; }
