typedef unsigned char stbi_uc;

extern "C" int __isa_available;   // 0x000000014198B180

#define stbi__div4(x) ((stbi_uc) ((x) >> 2))

// stb_image: stbi__resample_row_v_2, vertical 2x upsampling of one row (auto-vectorised by the compiler).
// 0x0000000140BF3DB0
stbi_uc* stbi__resample_row_v_2(stbi_uc* out, stbi_uc* in_near, stbi_uc* in_far, int w, int hs)
{
    // need to generate two samples vertically for every one in input
    int i;
    (void)hs;
    for (i = 0; i < w; ++i)
        out[i] = stbi__div4(3 * in_near[i] + in_far[i] + 2);
    return out;
}
