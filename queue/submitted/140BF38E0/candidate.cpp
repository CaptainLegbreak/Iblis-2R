typedef unsigned char stbi_uc;

#define stbi__err(x, y) 0

typedef struct
{
    int (*read)(void* user, char* data, int size);
    void (*skip)(void* user, int n);
    int (*eof)(void* user);
} stbi_io_callbacks;

typedef struct
{
    unsigned int img_x, img_y;
    int img_n, img_out_n;

    stbi_io_callbacks io;
    void* io_user_data;

    int read_from_callbacks;
    int buflen;
    stbi_uc buffer_start[128];

    stbi_uc* img_buffer, * img_buffer_end;
    stbi_uc* img_buffer_original, * img_buffer_original_end;
} stbi__context;

// The JPEG decoder state; only the header fields used here are spelled out.
typedef struct
{
    stbi__context* s;
    char pad08[0x4820 - 8];
    unsigned int code_buffer;               // 0x4820
    int code_bits;                          // 0x4824
    unsigned char marker;                   // 0x4828
    char pad4829[3];
    int nomore;                             // 0x482C
    int progressive;                        // 0x4830
    char pad4834[0x4848 - 0x4834];
    int jfif;                               // 0x4848
    int app14_color_transform;              // 0x484C
} stbi__jpeg;

#define STBI__MARKER_none  0xff
#define stbi__SOI(x)         ((x) == 0xd8)
#define stbi__SOF(x)         ((x) == 0xc0 || (x) == 0xc1 || (x) == 0xc2)
#define stbi__SOF_progressive(x)   ((x) == 0xc2)

enum
{
    STBI__SCAN_load = 0,
    STBI__SCAN_type,
    STBI__SCAN_header
};

stbi_uc stbi__get_marker(stbi__jpeg* j);   // 0x0000000140BF1A40
// iblis: differs stb_image names the decoder stbi__jpeg
int stbi__process_marker(stbi__jpeg* z, int m);   // 0x0000000140BF23A0
int stbi__process_frame_header(stbi__jpeg* z, int scan);   // 0x0000000140BF3280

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

// stb_image: stbi__decode_jpeg_header, reads markers up to the start of frame and parses the frame header.
// 0x0000000140BF38E0
int stbi__decode_jpeg_header(stbi__jpeg* z, int scan)
{
    int m;
    z->jfif = 0;
    z->app14_color_transform = -1; // valid values are 0,1,2
    z->marker = STBI__MARKER_none; // initialize cached marker to empty
    m = stbi__get_marker(z);
    if (!stbi__SOI(m)) return stbi__err("no SOI", "Corrupt JPEG");
    if (scan == STBI__SCAN_type) return 1;
    m = stbi__get_marker(z);
    while (!stbi__SOF(m)) {
        if (!stbi__process_marker(z, m)) return 0;
        m = stbi__get_marker(z);
        while (m == STBI__MARKER_none) {
            // some files have extra padding after their blocks, so ok, we'll scan
            if (stbi__at_eof(z->s)) return stbi__err("no SOF", "Corrupt JPEG");
            m = stbi__get_marker(z);
        }
    }
    z->progressive = stbi__SOF_progressive(m);
    if (!stbi__process_frame_header(z, scan)) return 0;
    return 1;
}
