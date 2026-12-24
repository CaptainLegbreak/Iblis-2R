// iblis: lang:c
int __cdecl abs(int x);
#pragma intrinsic(abs)

#define STBIW_UCHAR(x) (unsigned char) ((x) & 0xff)

extern int stbi__flip_vertically_on_write;   // 0x0000000141CFC1EC

static unsigned char stbiw__paeth(int a, int b, int c)
{
    int p = a + b - c, pa = abs(p - a), pb = abs(p - b), pc = abs(p - c);
    if (pa <= pb && pa <= pc) return STBIW_UCHAR(a);
    if (pb <= pc) return STBIW_UCHAR(b);
    return STBIW_UCHAR(c);
}

// 0x0000000141C442C8
static int firstmap[] = { 0,1,0,5,6 };
// 0x0000000141C442E0
static int mapping[] = { 0,1,2,3,4 };

// stb_image_write: stbiw__encode_png_line, applies one PNG filter to a scanline (n is 3 at every call, which LTCG
// folded in).
// 0x0000000140B85290
void stbiw__encode_png_line(unsigned char* pixels, int stride_bytes, int width, int height, int y, int n_unused, int filter_type, signed char* line_buffer)
{
    const int n = 3;
    int* mymap = (y != 0) ? mapping : firstmap;
    int i;
    int type = mymap[filter_type];
    unsigned char* z = pixels + stride_bytes * (stbi__flip_vertically_on_write ? height - 1 - y : y);
    int signed_stride = stbi__flip_vertically_on_write ? -stride_bytes : stride_bytes;
    for (i = 0; i < n; ++i) {
        switch (type) {
        case 0: line_buffer[i] = z[i]; break;
        case 1: line_buffer[i] = z[i]; break;
        case 2: line_buffer[i] = z[i] - z[i - signed_stride]; break;
        case 3: line_buffer[i] = z[i] - (z[i - signed_stride] >> 1); break;
        case 4: line_buffer[i] = (signed char)(z[i] - stbiw__paeth(0, z[i - signed_stride], 0)); break;
        case 5: line_buffer[i] = z[i]; break;
        case 6: line_buffer[i] = z[i]; break;
        }
    }
    switch (type) {
    case 0: for (i = n; i < width * n; ++i) line_buffer[i] = z[i]; break;
    case 1: for (i = n; i < width * n; ++i) line_buffer[i] = z[i] - z[i - n]; break;
    case 2: for (i = n; i < width * n; ++i) line_buffer[i] = z[i] - z[i - signed_stride]; break;
    case 3: for (i = n; i < width * n; ++i) line_buffer[i] = z[i] - ((z[i - n] + z[i - signed_stride]) >> 1); break;
    case 4: for (i = n; i < width * n; ++i) line_buffer[i] = z[i] - stbiw__paeth(z[i - n], z[i - signed_stride], z[i - signed_stride - n]); break;
    case 5: for (i = n; i < width * n; ++i) line_buffer[i] = z[i] - (z[i - n] >> 1); break;
    case 6: for (i = n; i < width * n; ++i) line_buffer[i] = z[i] - stbiw__paeth(z[i - n], 0, 0); break;
    }
}
