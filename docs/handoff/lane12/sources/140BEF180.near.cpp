typedef unsigned char stbi_uc;
typedef unsigned short stbi__uint16;

typedef struct stbi__context stbi__context;

typedef struct
{
    int bits_per_channel;
    int num_channels;
    int channel_order;
} stbi__result_info;

void* stbi__load_main(stbi__context* s, int* x, int* y, int* comp, int req_comp, stbi__result_info* ri, int bpc);   // 0x0000000140BEE840
void sub_0000000141585E48();   // 0x0000000141585E48
// iblis: differs the CRT malloc takes the size and returns the block
#define stbi__malloc(n)  ((void* (*)(unsigned long long))sub_0000000141585E48)(n)
void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the CRT free takes the block to release
#define STBI_FREE(p)  sub_000000014157AA04(p)
void stbi__vertical_flip(void* image, int w, int h, int bytes_per_pixel);   // 0x0000000140BEF060

extern int stbi__vertically_flip_on_load;   // 0x0000000141DEB3DC

static stbi_uc* stbi__convert_16_to_8(stbi__uint16* orig, int w, int h, int channels)
{
    int i;
    int img_len = w * h * channels;
    stbi_uc* reduced;

    reduced = (stbi_uc*)stbi__malloc(img_len);
    if (reduced == 0) return 0;

    for (i = 0; i < img_len; ++i)
        reduced[i] = (stbi_uc)((orig[i] >> 8) & 0xFF); // top half of each byte is sufficient approx of 16->8 bit scaling

    STBI_FREE(orig);
    return reduced;
}

// stb_image: stbi__load_and_postprocess_8bit, loads an image, narrows 16-bit results to 8 bits, flips it if asked.
// 0x0000000140BEF180
unsigned char* stbi__load_and_postprocess_8bit(stbi__context* s, int* x, int* y, int* comp)
{
    const int req_comp = 0;   // every caller asks for the file's own channel count
    stbi__result_info ri;
    void* result = stbi__load_main(s, x, y, comp, req_comp, &ri, 8);

    if (result == 0)
        return 0;

    if (ri.bits_per_channel != 8) {
        result = stbi__convert_16_to_8((stbi__uint16*)result, *x, *y, req_comp == 0 ? *comp : req_comp);
        // the published source also sets ri.bits_per_channel to 8 here; nothing reads it afterwards and the game drops it
    }

    if (stbi__vertically_flip_on_load) {
        int channels = req_comp ? req_comp : *comp;
        stbi__vertical_flip(result, *x, *y, channels);
    }

    return (unsigned char*)result;
}
