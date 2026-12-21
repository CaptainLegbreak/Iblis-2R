typedef unsigned char stbi_uc;

void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs the CRT free takes the block to release
#define STBI_FREE(p)  sub_000000014157AA04(p)   // the CRT free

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

// The JPEG decoder state; only the component table is spelled out.
typedef struct
{
    char pad00[0x46A0];
    stbi__jpeg_comp img_comp[4];            // 0x46A0
} stbi__jpeg;

// stb_image: stbi__free_jpeg_components, frees the buffers of the first ncomp components and returns why.
// 0x0000000140BF31F0
int stbi__free_jpeg_components(stbi__jpeg* z, int ncomp, int why)
{
    int i;
    for (i = 0; i < ncomp; ++i) {
        if (z->img_comp[i].raw_data) {
            STBI_FREE(z->img_comp[i].raw_data);
            z->img_comp[i].raw_data = 0;
            z->img_comp[i].data = 0;
        }
        if (z->img_comp[i].raw_coeff) {
            STBI_FREE(z->img_comp[i].raw_coeff);
            z->img_comp[i].raw_coeff = 0;
            z->img_comp[i].coeff = 0;
        }
        if (z->img_comp[i].linebuf) {
            STBI_FREE(z->img_comp[i].linebuf);
            z->img_comp[i].linebuf = 0;
        }
    }
    return why;
}
