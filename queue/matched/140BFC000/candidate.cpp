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

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

#define INT_MAX 2147483647

int stbi__get16be(stbi__context* s);   // 0x0000000140BEF430
// iblis: differs stb_image names the decoder input stbi__context
void sub_0000000141585E48();   // 0x0000000141585E48
// iblis: differs the CRT malloc takes the size and returns the block
#define stbi__malloc(n) ((void* (*)(unsigned long long))sub_0000000141585E48)(n)
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the CRT free takes the block to release
#define STBI_FREE(p) sub_000000014157AA04(p)
unsigned char* stbi__convert_format(unsigned char* data, int img_n, int req_comp, unsigned int x, unsigned int y);   // 0x0000000140BEF670
stbi_uc* stbi__pic_load_core(stbi__context* s, int width, int height, int* comp, stbi_uc* result);   // 0x0000000140BFB930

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

__forceinline stbi__uint32 stbi__get32be(stbi__context* s)
{
    stbi__uint32 z = stbi__get16be(s);
    return (z << 16) + stbi__get16be(s);
}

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
        return 1;   // mul-by-0 is always safe
    // portable way to check for no overflows in a*b
    return a <= INT_MAX / b;
}

// returns 1 if "a*b*c + add" has no negative terms/factors and doesn't overflow
static int stbi__mad3sizes_valid(int a, int b, int c, int add)
{
    return stbi__mul2sizes_valid(a, b) && stbi__mul2sizes_valid(a * b, c) &&
           stbi__addsizes_valid(a * b * c, add);
}

static void* stbi__malloc_mad3(int a, int b, int c, int add)
{
    if (!stbi__mad3sizes_valid(a, b, c, add))
        return 0;
    return stbi__malloc(a * b * c + add);
}

// stb_image: stbi__pic_load, loads a Softimage PIC image as RGBA, then converts it to the file's own channel count
// (every caller asks for req_comp 0, which LTCG folded in; the unused result info is gone too).
// 0x0000000140BFC000
void* stbi__pic_load(stbi__context* s, int* px, int* __restrict py, int* comp, int internal_comp)
{
    stbi_uc* result;
    int i, x, y;

    if (!comp)
        comp = &internal_comp;

    for (i = 0; i < 92; ++i)
        stbi__get8(s);

    x = stbi__get16be(s);
    y = stbi__get16be(s);
    if (stbi__at_eof(s))
        return 0;
    if (!stbi__mad3sizes_valid(x, y, 4, 0))
        return 0;

    stbi__get32be(s);   //skip `ratio'
    stbi__get16be(s);   //skip `fields'
    stbi__get16be(s);   //skip `pad'

    // intermediate buffer is RGBA
    result = (stbi_uc*)stbi__malloc_mad3(x, y, 4, 0);
    memset(result, 0xff, x * y * 4);

    if (!stbi__pic_load_core(s, x, y, comp, result))
    {
        STBI_FREE(result);
        result = 0;
    }
    int req_comp = *comp;   // req_comp is always 0 here, so it becomes *comp
    *px = x;
    *py = y;
    result = stbi__convert_format(result, 4, req_comp, x, y);

    { void* vRet = result; return vRet; }
}
