extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" unsigned long __cdecl _lrotl(unsigned long value, int shift);
#pragma intrinsic(_lrotl)

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;
typedef unsigned short stbi__uint16;
typedef int stbi__int32;
typedef short stbi__int16;
typedef unsigned long long size_t;
#define INT_MAX 2147483647

#define stbi__err(x, y) 0

typedef struct
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
} stbi_io_callbacks;

typedef struct
{
    stbi__uint32 img_x, img_y;
    int img_n, img_out_n;

    stbi_io_callbacks io;
    void* io_user_data;

    int read_from_callbacks;
    int buflen;
    stbi_uc buffer_start[128];

    stbi_uc* img_buffer, * img_buffer_end;
    stbi_uc* img_buffer_original, * img_buffer_original_end;
} stbi__context;

#define FAST_BITS   9  // larger handles more cases; smaller stomps less cache

// huffman decoding acceleration
typedef struct
{
    stbi_uc fast[1 << FAST_BITS];
    // weirdly, repacking this into AoS is a 10% speed loss, instead of a win
    stbi__uint16 code[256];
    stbi_uc values[256];
    stbi_uc size[257];
    unsigned int maxcode[18];
    int delta[17];   // old 'firstsymbol' - old 'firstcode'
} stbi__huffman;

// One colour component of the JPEG decoder.
struct stbi__jpeg_comp
{
    int id;
    int h, v;
    int tq;
    int hd, ha;
    int dc_pred;

    int x, y, w2, h2;
    stbi_uc* data;
    void* raw_data, * raw_coeff;
    stbi_uc* linebuf;
    short* coeff;   // progressive only
    int coeff_w, coeff_h; // number of 8x8 coefficient blocks
};

// The JPEG decoder state; only the fields used here are spelled out.
typedef struct
{
    stbi__context* s;
    stbi__huffman huff_dc[4];               // 0x0008
    stbi__huffman huff_ac[4];               // 0x1A48
    stbi__uint16 dequant[4][64];            // 0x3488
    stbi__int16 fast_ac[4][1 << FAST_BITS]; // 0x3688

    // sizes for components, interleaved MCUs
    int img_h_max, img_v_max;               // 0x4688
    int img_mcu_x, img_mcu_y;               // 0x4690
    int img_mcu_w, img_mcu_h;               // 0x4698

    stbi__jpeg_comp img_comp[4];            // 0x46A0
    unsigned int code_buffer;               // 0x4820
    int code_bits;                          // 0x4824
    unsigned char marker;                   // 0x4828
    char pad4829[3];
    int nomore;                             // 0x482C
    int progressive;                        // 0x4830
    int spec_start;                         // 0x4834
    int spec_end;                           // 0x4838
    int succ_high;                          // 0x483C
    int succ_low;                           // 0x4840
    int eob_run;                            // 0x4844
    int jfif;                               // 0x4848
    int app14_color_transform;              // 0x484C
    int rgb;                                // 0x4850

    int scan_n, order[4];                   // 0x4854
    int restart_interval, todo;             // 0x4868
    // kernels
    void (*idct_block_kernel)(stbi_uc* out, int out_stride, short data[64]);   // 0x4870
} stbi__jpeg;

#define STBI_ASSERT(x)
#define stbi_lrot(x,y)  _lrotl(x,y)


#define STBI__MARKER_none  0xff
#define stbi__DNL(x)         ((x) == 0xdc)
#define stbi__SOS(x)         ((x) == 0xda)
#define stbi__EOI(x)         ((x) == 0xd9)

enum
{
    STBI__SCAN_load = 0,
    STBI__SCAN_type,
    STBI__SCAN_header
};

void stbi__grow_buffer_unsafe(stbi__jpeg* j);   // 0x0000000140B750A0
// iblis: differs stb_image names the decoder stbi__jpeg

int stbi__get16be(stbi__context* s);   // 0x0000000140B74840
// iblis: differs stb_image names the decoder input stbi__context

static void stbi__refill_buffer(stbi__context* s)
{
    int (*read)(void* user, char* data, int size) = s->io.read;
    int n = read(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0) {
        // at end of file, treat same as if from memory, but need to handle case
        // where s->img_buffer isn't pointing to safe memory, e.g. 0-byte file
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}

__forceinline stbi_uc stbi__get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks) {
        stbi__refill_buffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

void sub_00000001414F7728();   // 0x00000001414F7728
// iblis: differs the CRT malloc takes the size and returns the block
#define stbi__malloc(n)  ((void* (*)(unsigned long long))sub_00000001414F7728)(n)
int stbi__free_jpeg_components(stbi__jpeg* z, int ncomp, int why);   // 0x0000000140B78600

// return 1 if the sum is valid, 0 on overflow.
// negative terms are considered invalid.
static int stbi__addsizes_valid(int a, int b)
{
    if (b < 0) return 0;
    // now 0 <= b <= INT_MAX, hence also
    // 0 <= INT_MAX - b <= INTMAX.
    // And "a + b <= INT_MAX" (which might overflow) is the
    // same as a <= INT_MAX - b (no overflow)
    return a <= INT_MAX - b;
}

// returns 1 if the product is valid, 0 on overflow.
// negative factors are considered invalid.
static int stbi__mul2sizes_valid(int a, int b)
{
    if (a < 0 || b < 0) return 0;
    if (b == 0) return 1; // mul-by-0 is always safe
    // portable way to check for no overflows in a*b
    return a <= INT_MAX / b;
}

// returns 1 if "a*b + add" has no negative terms/factors and doesn't overflow
static int stbi__mad2sizes_valid(int a, int b, int add)
{
    return stbi__mul2sizes_valid(a, b) && stbi__addsizes_valid(a * b, add);
}

// returns 1 if "a*b*c + add" has no negative terms/factors and doesn't overflow
static int stbi__mad3sizes_valid(int a, int b, int c, int add)
{
    return stbi__mul2sizes_valid(a, b) && stbi__mul2sizes_valid(a * b, c) &&
        stbi__addsizes_valid(a * b * c, add);
}

// mallocs with size overflow checking
static void* stbi__malloc_mad2(int a, int b, int add)
{
    if (!stbi__mad2sizes_valid(a, b, add)) return 0;
    return stbi__malloc(a * b + add);
}

static void* stbi__malloc_mad3(int a, int b, int c, int add)
{
    if (!stbi__mad3sizes_valid(a, b, c, add)) return 0;
    return stbi__malloc(a * b * c + add);
}

// stb_image: stbi__process_frame_header, reads a JPEG start-of-frame header and, for a full load, sizes the MCUs
// and allocates each component's buffers.
// 0x0000000140B78690
int stbi__process_frame_header(stbi__jpeg* z, int scan)
{
    stbi__context* s = z->s;
    int Lf, p, i, q, h_max = 1, v_max = 1, c;
    Lf = stbi__get16be(s);         if (Lf < 11) return stbi__err("bad SOF len", "Corrupt JPEG"); // JPEG
    p = stbi__get8(s);            if (p != 8) return stbi__err("only 8-bit", "JPEG format not supported: 8-bit only"); // JPEG baseline
    s->img_y = stbi__get16be(s);   if (s->img_y == 0) return stbi__err("no header height", "JPEG format not supported: delayed height"); // Legal, but we don't handle it--but neither does IJG
    s->img_x = stbi__get16be(s);   if (s->img_x == 0) return stbi__err("0 width", "Corrupt JPEG"); // JPEG requires
    c = stbi__get8(s);
    if (c != 3 && c != 1 && c != 4) return stbi__err("bad component count", "Corrupt JPEG");
    s->img_n = c;
    for (i = 0; i < c; ++i) {
        z->img_comp[i].data = 0;
        z->img_comp[i].linebuf = 0;
    }

    if (Lf != 8 + 3 * s->img_n) return stbi__err("bad SOF len", "Corrupt JPEG");

    z->rgb = 0;
    for (i = 0; i < s->img_n; ++i) {
        static const unsigned char rgb[3] = { 'R', 'G', 'B' };
        z->img_comp[i].id = stbi__get8(s);
        if (s->img_n == 3 && z->img_comp[i].id == rgb[i])
            ++z->rgb;
        q = stbi__get8(s);
        z->img_comp[i].h = (q >> 4);  if (!z->img_comp[i].h || z->img_comp[i].h > 4) return stbi__err("bad H", "Corrupt JPEG");
        z->img_comp[i].v = q & 15;    if (!z->img_comp[i].v || z->img_comp[i].v > 4) return stbi__err("bad V", "Corrupt JPEG");
        z->img_comp[i].tq = stbi__get8(s);  if (z->img_comp[i].tq > 3) return stbi__err("bad TQ", "Corrupt JPEG");
    }

    if (scan != STBI__SCAN_load) return 1;

    if (!stbi__mad3sizes_valid(s->img_x, s->img_y, s->img_n, 0)) return stbi__err("too large", "Image too large to decode");

    for (i = 0; i < s->img_n; ++i) {
        if (z->img_comp[i].h > h_max) h_max = z->img_comp[i].h;
        if (z->img_comp[i].v > v_max) v_max = z->img_comp[i].v;
    }

    // compute interleaved mcu info
    z->img_h_max = h_max;
    z->img_v_max = v_max;
    z->img_mcu_w = h_max * 8;
    z->img_mcu_h = v_max * 8;
    // these sizes can't be more than 17 bits
    z->img_mcu_x = (s->img_x + z->img_mcu_w - 1) / z->img_mcu_w;
    z->img_mcu_y = (s->img_y + z->img_mcu_h - 1) / z->img_mcu_h;

    for (i = 0; i < s->img_n; ++i) {
        // number of effective pixels (e.g. for non-interleaved MCU)
        z->img_comp[i].x = (s->img_x * z->img_comp[i].h + h_max - 1) / h_max;
        z->img_comp[i].y = (s->img_y * z->img_comp[i].v + v_max - 1) / v_max;
        // to simplify generation, we'll allocate enough memory to decode
        // the bogus oversized data from using interleaved MCUs and their
        // big blocks (e.g. a 16x16 iMCU on an image of width 33); we won't
        // discard the extra data until colorspace conversion
        //
        // img_mcu_x, img_mcu_y: <=17 bits; comp[i].h and .v are <=4 (checked earlier)
        // so these muls can't overflow with 32-bit ints (which we require)
        z->img_comp[i].w2 = z->img_mcu_x * z->img_comp[i].h * 8;
        z->img_comp[i].h2 = z->img_mcu_y * z->img_comp[i].v * 8;
        z->img_comp[i].coeff = 0;
        z->img_comp[i].raw_coeff = 0;
        z->img_comp[i].linebuf = 0;
        z->img_comp[i].raw_data = stbi__malloc_mad2(z->img_comp[i].w2, z->img_comp[i].h2, 15);
        if (z->img_comp[i].raw_data == 0)
            return stbi__free_jpeg_components(z, i + 1, stbi__err("outofmem", "Out of memory"));
        // align blocks for idct using mmx/sse
        z->img_comp[i].data = (stbi_uc*)(((size_t)z->img_comp[i].raw_data + 15) & ~15);
        if (z->progressive) {
            // w2, h2 are multiples of 8 (see above)
            z->img_comp[i].coeff_w = z->img_comp[i].w2 / 8;
            z->img_comp[i].coeff_h = z->img_comp[i].h2 / 8;
            z->img_comp[i].raw_coeff = stbi__malloc_mad3(z->img_comp[i].w2, z->img_comp[i].h2, sizeof(short), 15);
            if (z->img_comp[i].raw_coeff == 0)
                return stbi__free_jpeg_components(z, i + 1, stbi__err("outofmem", "Out of memory"));
            z->img_comp[i].coeff = (short*)(((size_t)z->img_comp[i].raw_coeff + 15) & ~15);
        }
    }

    return 1;
}
