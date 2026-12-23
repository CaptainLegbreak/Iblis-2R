// zlib 1.2.11's inflateInit2_ (Source/Storm/zlib/inflate.c), with inflateReset2 and inflateStateCheck inlined.
// LTCG dropped the constant version and stream_size arguments and their check.
typedef void* (*alloc_func)(void* opaque, unsigned int items, unsigned int size);
typedef void (*free_func)(void* opaque, void* address);

struct inflate_state;

void* sub_0000000140BDC2B0(void* opaque, unsigned int items, unsigned int size);   // 0x0000000140BDC2B0
void sub_0000000140BDC2C0(void* opaque, void* ptr);   // 0x0000000140BDC2C0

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

// inflateReset
struct z_stream;
typedef z_stream* z_streamp;
int inflateReset(z_streamp strm);   // 0x0000000140BD7FB0

static inline int inflateReset2(z_stream_s* strm, int windowBits)
{
    int wrap;
    inflate_state* state;

    /* get the state */
    if (inflateStateCheck(strm))
        return -2;
    state = strm->state;

    /* extract wrap request from windowBits parameter */
    if (windowBits < 0)
    {
        wrap = 0;
        windowBits = -windowBits;
    }
    else
    {
        wrap = (windowBits >> 4) + 5;
        if (windowBits < 48)
            windowBits &= 15;
    }

    /* set number of window bits, free window if different */
    if (windowBits && (windowBits < 8 || windowBits > 15))
        return -2;
    if (state->window != 0 && state->wbits != (unsigned)windowBits)
    {
        (*strm->zfree)(strm->opaque, state->window);
        state->window = 0;
    }

    /* update state and reset the rest of it */
    state->wrap = wrap;
    state->wbits = (unsigned)windowBits;
    return inflateReset((z_stream*)strm);
}

// 0x0000000140BD80B0
int sub_0000000140BD80B0(z_stream_s* strm, int windowBits)
{
    int ret;
    inflate_state* state;

    if (strm == 0)
        return -2;
    strm->msg = 0; /* in case we return an error */
    if (strm->zalloc == 0)
    {
        strm->zalloc = sub_0000000140BDC2B0;
        strm->opaque = 0;
    }
    if (strm->zfree == 0)
        strm->zfree = sub_0000000140BDC2C0;
    state = (inflate_state*)(*strm->zalloc)(strm->opaque, 1, sizeof(inflate_state));
    if (state == 0)
        return -4;
    strm->state = state;
    state->strm = strm;
    state->window = 0;
    state->mode = HEAD; /* to pass state test in inflateReset2() */
    ret = inflateReset2(strm, windowBits);
    if (ret != 0)
    {
        (*strm->zfree)(strm->opaque, state);
        strm->state = 0;
    }
    return ret;
}
