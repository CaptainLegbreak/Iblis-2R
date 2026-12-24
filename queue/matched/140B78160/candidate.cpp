typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;
typedef unsigned short stbi__uint16;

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
    char pad08[0x3488 - 8];
    stbi__uint16 dequant[4][64];            // 0x3488
    char pad3688[0x46A0 - 0x3688];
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
    int restart_interval;                   // 0x4868
    char pad486C[4];
    // kernels
    void (*idct_block_kernel)(stbi_uc* out, int out_stride, short data[64]);   // 0x4870
} stbi__jpeg;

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

// stb_image: stbi__process_scan_header, reads a JPEG start-of-scan header: the components in the scan and the
// spectral selection and successive approximation fields.
// 0x0000000140B78160
int stbi__process_scan_header(stbi__jpeg* z)
{
    int i;
    int Ls = stbi__get16be(z->s);
    z->scan_n = stbi__get8(z->s);
    if (z->scan_n < 1 || z->scan_n > 4 || z->scan_n > (int)z->s->img_n) return stbi__err("bad SOS component count", "Corrupt JPEG");
    if (Ls != 6 + 2 * z->scan_n) return stbi__err("bad SOS len", "Corrupt JPEG");
    for (i = 0; i < z->scan_n; ++i) {
        int id = stbi__get8(z->s), which;
        int q = stbi__get8(z->s);
        for (which = 0; which < z->s->img_n; ++which)
            if (z->img_comp[which].id == id)
                break;
        if (which == z->s->img_n) return 0; // no match
        z->img_comp[which].hd = q >> 4;   if (z->img_comp[which].hd > 3) return stbi__err("bad DC huff", "Corrupt JPEG");
        z->img_comp[which].ha = q & 15;   if (z->img_comp[which].ha > 3) return stbi__err("bad AC huff", "Corrupt JPEG");
        z->order[i] = which;
    }

    {
        int aa;
        z->spec_start = stbi__get8(z->s);
        z->spec_end = stbi__get8(z->s); // should be 63, but might be 0
        aa = stbi__get8(z->s);
        z->succ_high = (aa >> 4);
        z->succ_low = (aa & 15);
        if (z->progressive) {
            if (z->spec_start > 63 || z->spec_end > 63 || z->spec_start > z->spec_end || z->succ_high > 13 || z->succ_low > 13)
                return stbi__err("bad SOS", "Corrupt JPEG");
        }
        else {
            if (z->spec_start != 0) return stbi__err("bad SOS", "Corrupt JPEG");
            if (z->succ_high != 0 || z->succ_low != 0) return stbi__err("bad SOS", "Corrupt JPEG");
            z->spec_end = 63;
        }
    }

    return 1;
}
