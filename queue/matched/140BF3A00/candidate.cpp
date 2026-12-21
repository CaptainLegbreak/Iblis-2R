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
    char pad4834[0x4868 - 0x4834];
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

int stbi__get16be(stbi__context* s);   // 0x0000000140BEF430
// iblis: differs stb_image names the decoder input stbi__context
stbi_uc stbi__get_marker(stbi__jpeg* j);   // 0x0000000140BF1A40
// iblis: differs stb_image names the decoder stbi__jpeg
int stbi__parse_entropy_coded_data(stbi__jpeg* z);   // 0x0000000140BF1B90
int stbi__process_marker(stbi__jpeg* z, int m);   // 0x0000000140BF23A0
int stbi__process_scan_header(stbi__jpeg* z);   // 0x0000000140BF2D50
int stbi__decode_jpeg_header(stbi__jpeg* z, int scan);   // 0x0000000140BF38E0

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

__forceinline int stbi__at_eof(stbi__context* s)
{
    if (s->io.read) {
        int (*eof)(void* user) = s->io.eof;
        if (!eof(s->io_user_data)) return 0;
        // if feof() is true, check if buffer = end
        // special case: we've only got the special 0 character at the end
        if (s->read_from_callbacks == 0) return 1;
    }

    return s->img_buffer >= s->img_buffer_end;
}

static void stbi__jpeg_dequantize(short* data, stbi__uint16* dequant)
{
    int i;
    for (i = 0; i < 64; ++i)
        data[i] *= dequant[i];
}

static void stbi__jpeg_finish(stbi__jpeg* z)
{
    if (z->progressive) {
        // dequantize and idct the data
        int i, j, n;
        for (n = 0; n < z->s->img_n; ++n) {
            int w = (z->img_comp[n].x + 7) >> 3;
            int h = (z->img_comp[n].y + 7) >> 3;
            for (j = 0; j < h; ++j) {
                for (i = 0; i < w; ++i) {
                    short* data = z->img_comp[n].coeff + 64 * (i + j * z->img_comp[n].coeff_w);
                    stbi__jpeg_dequantize(data, z->dequant[z->img_comp[n].tq]);
                    z->idct_block_kernel(z->img_comp[n].data + z->img_comp[n].w2 * j * 8 + i * 8, z->img_comp[n].w2, data);
                }
            }
        }
    }
}

// stb_image: stbi__decode_jpeg_image, decodes the scans of a JPEG up to the end-of-image marker.
// 0x0000000140BF3A00
int stbi__decode_jpeg_image(stbi__jpeg* j)
{
    int m;
    for (m = 0; m < 4; m++) {
        j->img_comp[m].raw_data = 0;
        j->img_comp[m].raw_coeff = 0;
    }
    j->restart_interval = 0;
    if (!stbi__decode_jpeg_header(j, STBI__SCAN_load)) return 0;
    m = stbi__get_marker(j);
    while (!stbi__EOI(m)) {
        if (stbi__SOS(m)) {
            if (!stbi__process_scan_header(j)) return 0;
            if (!stbi__parse_entropy_coded_data(j)) return 0;
            if (j->marker == STBI__MARKER_none) {
                // handle 0s at the end of image data from IP Kamera 9060
                while (!stbi__at_eof(j->s)) {
                    int x = stbi__get8(j->s);
                    if (x == 255) {
                        j->marker = stbi__get8(j->s);
                        break;
                    }
                }
                // if we reach eof without hitting a marker, stbi__get_marker() below will fail and we'll eventually return 0
            }
        }
        else if (stbi__DNL(m)) {
            int Ld = stbi__get16be(j->s);
            stbi__uint32 NL = stbi__get16be(j->s);
            if (Ld != 4) return stbi__err("bad DNL len", "Corrupt JPEG");
            if (NL != j->s->img_y) return stbi__err("bad DNL height", "Corrupt JPEG");
        }
        else {
            if (!stbi__process_marker(j, m)) return 0;
        }
        m = stbi__get_marker(j);
    }
    if (j->progressive)
        stbi__jpeg_finish(j);
    return 1;
}
