// zlib's inflateEnd (Source/Storm/zlib/inflate.c), with inflateStateCheck inlined.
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

// 0x0000000140BD9B20
int sub_0000000140BD9B20(z_stream_s* strm)
{
    inflate_state* state;
    if (inflateStateCheck(strm))
        return -2;
    state = strm->state;
    if (state->window != 0)
        (*strm->zfree)(strm->opaque, state->window);
    (*strm->zfree)(strm->opaque, strm->state);
    strm->state = 0;
    return 0;
}
