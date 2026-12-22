extern "C" int __cdecl strcmp(const char* a, const char* b);
extern "C" int __cdecl strncmp(const char* a, const char* b, unsigned long long n);

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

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

    stbi_uc *img_buffer, *img_buffer_end;
    stbi_uc *img_buffer_original, *img_buffer_original_end;
} stbi__context;

static void stbi__refill_buffer(stbi__context* s)
{
    int (*read)(void* user, char* data, int size) = s->io.read;
    int n = read(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        // at end of file, treat same as if from memory, but need to handle case
        // where s->img_buffer isn't pointing to safe memory, e.g. 0-byte file
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}

__forceinline stbi_uc stbi__get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi__refill_buffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

__forceinline int stbi__at_eof(stbi__context* s)
{
    if (s->io.read)
    {
        int (*eof)(void* user) = s->io.eof;
        if (!eof(s->io_user_data))
            return 0;
        // if feof() is true, check if buffer = end
        // special case: we've only got the special 0 character at the end
        if (s->read_from_callbacks == 0)
            return 1;
    }

    return s->img_buffer >= s->img_buffer_end;
}

#define INT_MAX 2147483647
#define STBI__HDR_BUFLEN 1024

void sub_0000000141585E48(); // 0x0000000141585E48
// iblis: differs the CRT malloc takes the size and returns the block
#define stbi__malloc(n) ((void* (*)(unsigned long long))sub_0000000141585E48)(n)
void sub_000000014157AA04(void* pMemory); // 0x000000014157AA04
// iblis: differs the CRT free takes the block to release
#define STBI_FREE(p) sub_000000014157AA04(p)
long sub_00000001415821DC(const char* pString, char** ppEnd, int nBase); // 0x00000001415821DC
// the CRT strtol
#define strtol sub_00000001415821DC
int stbi__getn(stbi__context* s, stbi_uc* buffer, int n); // 0x0000000140BEF360
// iblis: differs stb_image names the stream stbi__context
char* stbi__hdr_gettoken(stbi__context* z, char* buffer);            // 0x0000000140BFDB30
void stbi__hdr_convert(float* output, stbi_uc* input, int req_comp); // 0x0000000140BFDD80

// return 1 if the sum is valid, 0 on overflow.
// negative terms are considered invalid.
static int stbi__addsizes_valid(int a, int b)
{
    if (b < 0)
        return 0;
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
    if (a < 0 || b < 0)
        return 0;
    if (b == 0)
        return 1; // mul-by-0 is always safe
    // portable way to check for no overflows in a*b
    return a <= INT_MAX / b;
}

// returns 1 if "a*b + add" has no negative terms/factors and doesn't overflow
static int stbi__mad2sizes_valid(int a, int b, int add)
{
    return stbi__mul2sizes_valid(a, b) && stbi__addsizes_valid(a * b, add);
}

// returns 1 if "a*b*c*d + add" has no negative terms/factors and doesn't overflow
static int stbi__mad4sizes_valid(int a, int b, const int& c, int d, int add)
{ int v_c = c;
    return stbi__mul2sizes_valid(a, b) && stbi__mul2sizes_valid(a * b, v_c) &&
           stbi__mul2sizes_valid(a * b * v_c, d) && stbi__addsizes_valid(a * b * v_c * d, add);
}

static void* stbi__malloc_mad2(int a, int b, int add)
{
    if (!stbi__mad2sizes_valid(a, b, add))
        return 0;
    return stbi__malloc(a * b + add);
}

static void* stbi__malloc_mad4(int a, int b, int c, int d, int add)
{
    if (!stbi__mad4sizes_valid(a, b, c, d, add))
        return 0;
    return stbi__malloc(a * b * c * d + add);
}

// stb_image: stbi__hdr_load, loads a Radiance HDR image as floats (req_comp is 0 at every call, which LTCG folded in).
// 0x0000000140BFDEB0
float* stbi__hdr_load(stbi__context* s, int* x, int* y, int* comp)
{
    int req_comp = 0;
    char buffer[STBI__HDR_BUFLEN];
    char* token;
    int valid = 0;
    int width, height;
    stbi_uc* scanline;
    float* hdr_data;
    int len;
    unsigned char count, value;
    int i, j, k, c1, c2, z;
    const char* headerToken;

    // Check identifier
    headerToken = stbi__hdr_gettoken(s, buffer);
    if (strcmp(headerToken, "#?RADIANCE") != 0 && strcmp(headerToken, "#?RGBE") != 0)
        return 0;

    // Parse header
    for (;;)
    {
        token = stbi__hdr_gettoken(s, buffer);
        if (token[0] == 0)
            break;
        if (strcmp(token, "FORMAT=32-bit_rle_rgbe") == 0)
            valid = 1;
    }

    if (!valid)
        return 0;

    // Parse width and height
    // can't use sscanf() if we're not using stdio!
    token = stbi__hdr_gettoken(s, buffer);
    if (strncmp(token, "-Y ", 3))
        return 0;
    token += 3;
    height = (int)strtol(token, &token, 10);
    while (*token == ' ')
        ++token;
    if (strncmp(token, "+X ", 3))
        return 0;
    token += 3;
    width = (int)strtol(token, 0, 10);

    *x = width;
    *y = height;

    if (comp)
        *comp = 3;
    if (req_comp == 0)
        req_comp = 3;

    if (!stbi__mad4sizes_valid(width, height, req_comp, sizeof(float), 0))
        return 0;

    // Read data
    hdr_data = (float*)stbi__malloc_mad4(width, height, req_comp, sizeof(float), 0);
    if (!hdr_data)
        return 0;

    // Load image data
    // image data is stored as some number of sca
    if (width < 8 || width >= 32768)
    {
        // Read flat data
        for (j = 0; j < height; ++j)
        {
            for (i = 0; i < width; ++i)
            {
                stbi_uc rgbe[4];
            main_decode_loop:
                stbi__getn(s, rgbe, 4);
                stbi__hdr_convert(hdr_data + j * width * req_comp + i * req_comp, rgbe, req_comp);
            }
        }
    }
    else
    {
        // Read RLE-encoded data
        scanline = 0;

        for (j = 0; j < height; ++j)
        {
            c1 = stbi__get8(s);
            c2 = stbi__get8(s);
            len = stbi__get8(s);
            if (c1 != 2 || c2 != 2 || (len & 0x80))
            {
                // not run-length encoded, so we have to actually use THIS data as a decoded
                // pixel (note this can't be a valid pixel--one of RGB must be >= 128)
                stbi_uc rgbe[4];
                rgbe[0] = (stbi_uc)c1;
                rgbe[1] = (stbi_uc)c2;
                rgbe[2] = (stbi_uc)len;
                rgbe[3] = (stbi_uc)stbi__get8(s);
                stbi__hdr_convert(hdr_data, rgbe, req_comp);
                i = 1;
                j = 0;
                STBI_FREE(scanline);
                goto main_decode_loop; // yes, this makes no sense
            }
            len <<= 8;
            len |= stbi__get8(s);
            if (len != width)
            {
                STBI_FREE(hdr_data);
                STBI_FREE(scanline);
                return 0;
            }
            if (scanline == 0)
            {
                scanline = (stbi_uc*)stbi__malloc_mad2(width, 4, 0);
                if (!scanline)
                {
                    STBI_FREE(hdr_data);
                    return 0;
                }
            }

            for (k = 0; k < 4; ++k)
            {
                int nleft;
                i = 0;
                while ((nleft = width - i) > 0)
                {
                    count = stbi__get8(s);
                    if (count > 128)
                    {
                        // Run
                        value = stbi__get8(s);
                        count -= 128;
                        if (count > nleft)
                        {
                            STBI_FREE(hdr_data);
                            STBI_FREE(scanline);
                            return 0;
                        }
                        for (z = 0; z < count; ++z)
                            scanline[i++ * 4 + k] = value;
                    }
                    else
                    {
                        // Dump
                        if (count > nleft)
                        {
                            STBI_FREE(hdr_data);
                            STBI_FREE(scanline);
                            return 0;
                        }
                        for (z = 0; z < count; ++z)
                            scanline[i++ * 4 + k] = stbi__get8(s);
                    }
                }
            }
            for (i = 0; i < width; ++i)
                stbi__hdr_convert(hdr_data + (j * width + i) * req_comp, scanline + i * 4, req_comp);
        }
        if (scanline)
            STBI_FREE(scanline);
    }

    return hdr_data;
}
