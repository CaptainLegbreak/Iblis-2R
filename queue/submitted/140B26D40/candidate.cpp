// zlib 1.2.11's uncompress (Source/Storm/zlib/uncompr.c), run out of a block on the stack that falls back to the heap.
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

// inflateInit2_
int sub_0000000140BD80B0(z_stream_s* strm, int windowBits);   // 0x0000000140BD80B0
extern "C" int inflate(z_stream_s* strm, int flush);   // 0x0000000140BD8320

static inline int inflateEnd(z_stream_s* strm)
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

struct Block_0000000140B26B20
{
    char* pCursor;   // 0x00
    unsigned int nCapacity;   // 0x08
    char unk0x0C[0x04];
    char* pBase;   // 0x10
};

void* sub_0000000140B26B20(Block_0000000140B26B20* pBlock, unsigned int nCount, unsigned int nSize);   // 0x0000000140B26B20
struct StackBlock_0000000140B26D40
{
    Block_0000000140B26B20 tBlock;   // 0x00
    char tBuffer[0xB798];   // 0x18
};

void sub_0000000140B26B80(Block_0000000140B26B20* pBlock, void* pMemory);   // 0x0000000140B26B80
// iblis: differs its definition is a member of the block; it is passed here as zlib's zfree, a plain function

// 0x0000000140B26D40
int sub_0000000140B26D40(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long sourceLen)
{
    StackBlock_0000000140B26D40 tStack;
    z_stream_s stream;
    int err;

    stream.next_in = source;
    stream.avail_in = sourceLen;
    stream.next_out = dest;
    stream.avail_out = *destLen;
    tStack.tBlock.pCursor = tStack.tBuffer;
    tStack.tBlock.nCapacity = sizeof(tStack.tBuffer);
    tStack.tBlock.pBase = tStack.tBuffer;
    stream.zalloc = (alloc_func)sub_0000000140B26B20;
    stream.zfree = (free_func)sub_0000000140B26B80;
    stream.opaque = &tStack.tBlock;

    err = sub_0000000140BD80B0(&stream, 15);
    if (err != 0)
        return err;

    err = inflate(&stream, 4);
    if (err != 1)
    {
        inflateEnd(&stream);
        return err == 0 ? -5 : err;
    }
    *destLen = stream.total_out;
    return inflateEnd(&stream);
}
