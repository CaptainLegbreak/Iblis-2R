typedef unsigned char stbi_uc;

#define STBI_NOTUSED(v)  (void)sizeof(v)

// stb_image: stbi__resample_row_generic, nearest-neighbour upsampling (each input byte repeated hs times).
// 0x0000000140BF4390
stbi_uc* stbi__resample_row_generic(stbi_uc* out, stbi_uc* in_near, stbi_uc* in_far, int w, int hs)
{
    // resample with nearest-neighbor
    int i, j;
    STBI_NOTUSED(in_far);
    for (i = 0; i < w; ++i)
        for (j = 0; j < hs; ++j)
            out[i * hs + j] = in_near[i];
    return out;
}
