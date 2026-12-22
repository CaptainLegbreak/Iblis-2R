#include <string.h>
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


struct inflate_state
{
    z_stream_s* strm;                // 0x00
    int mode;                        // 0x08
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


// zlib 1.2.11's updatewindow (Source/Storm/zlib/inflate.c): copies the last output into the sliding window,
// allocating the window on first use.
// 0x0000000140BD8210
int sub_0000000140BD8210(z_stream_s* strm, const unsigned char* end, unsigned copy)
{
    inflate_state* state;
    unsigned dist;

    state = strm->state;

    /* if it hasn't been done already, allocate space for the window */
    if (state->window == 0) {
        state->window = (unsigned char*)(*strm->zalloc)(strm->opaque, 1U << state->wbits, sizeof(unsigned char));
        if (state->window == 0) return 1;
    }

    /* if window not in use yet, initialize */
    if (state->wsize == 0) {
        state->wsize = 1U << state->wbits;
        state->wnext = 0;
        state->whave = 0;
    }

    /* copy state->wsize or less output bytes into the circular window */
    if (copy >= state->wsize) {
        memcpy(state->window, end - state->wsize, state->wsize);
        state->wnext = 0;
        state->whave = state->wsize;
    }
    else {
        dist = state->wsize - state->wnext;
        if (dist > copy) dist = copy;
        memcpy(state->window + state->wnext, end - copy, dist);
        copy -= dist;
        if (copy) {
            memcpy(state->window, end - copy, copy);
            state->wnext = copy;
            state->whave = state->wsize;
        }
        else {
            state->wnext += dist;
            if (state->wnext == state->wsize) state->wnext = 0;
            if (state->whave < state->wsize) state->whave += dist;
        }
    }
    return 0;
}
