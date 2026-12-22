// PCRE's JIT callout helper (pcre_jit_compile.c, do_callout): fills the callout block from the JIT's arguments and
// its output vector, then calls the user's callout; with no callout set it returns 0.
typedef unsigned char pcre_uchar;
typedef const char* PCRE_SPTR;

struct pcre_callout_block
{
    int version;                            // 0x00
    int callout_number;                     // 0x04
    int* offset_vector;                     // 0x08
    PCRE_SPTR subject;                      // 0x10
    int subject_length;                     // 0x18
    int start_match;                        // 0x1C
    int current_position;                   // 0x20
    int capture_top;                        // 0x24
    int capture_last;                       // 0x28
    void* callout_data;                     // 0x30
};

struct jit_arguments
{
    void* stack;                            // 0x00
    void* str;                              // 0x08
    const pcre_uchar* begin;                // 0x10
    const pcre_uchar* end;                  // 0x18
    int* offsets;                           // 0x20
    pcre_uchar* uchar_ptr;                  // 0x28
    pcre_uchar* mark_ptr;                   // 0x30
    void* callout_data;                     // 0x38
    void* match_limit;                      // 0x40
    int real_offset_count;                  // 0x48
};

typedef int (*pcre_callout_fn)(pcre_callout_block*);
extern pcre_callout_fn g_0000000141E105A0;   // 0x0000000141E105A0

// 0x00000001412FDCF0
int do_callout(jit_arguments* arguments, pcre_callout_block* callout_block, pcre_uchar** jit_ovector)
{
    const pcre_uchar* begin = arguments->begin;
    int* offset_vector = arguments->offsets;
    int offset_count = arguments->real_offset_count;
    int i;
    pcre_callout_fn callout = g_0000000141E105A0;

    if (callout == nullptr)
        return 0;

    callout_block->version = 2;
    callout_block->callout_data = arguments->callout_data;

    callout_block->subject_length = (int)(arguments->end - arguments->begin);
    callout_block->start_match = (int)((pcre_uchar*)callout_block->subject - arguments->begin);
    callout_block->current_position = (int)((pcre_uchar*)callout_block->offset_vector - arguments->begin);
    callout_block->subject = (PCRE_SPTR)begin;
    callout_block->capture_top = 0;
    callout_block->offset_vector = offset_vector;
    for (i = 2; i < offset_count; i += 2)
    {
        offset_vector[i] = (int)(jit_ovector[i] - begin);
        offset_vector[i + 1] = (int)(jit_ovector[i + 1] - begin);
        if (jit_ovector[i] >= begin)
            callout_block->capture_top = i;
    }

    callout_block->capture_top = (callout_block->capture_top >> 1) + 1;
    if (offset_count > 0)
        offset_vector[0] = -1;
    if (offset_count > 1)
        offset_vector[1] = -1;
    return (*callout)(callout_block);
}
