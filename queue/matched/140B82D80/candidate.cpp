extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

typedef unsigned char stbi_uc;

typedef struct stbi__context stbi__context;

// The GIF decoder state; only the fields used here are spelled out.
typedef struct
{
    int w, h;
    stbi_uc* out;                 // output buffer (always 4 components)
    stbi_uc* background;          // The current "background" as far as a gif is concerned
    stbi_uc* history;
    char pad20[0x8870 - 0x20];
} stbi__gif;

void sub_00000001414E8158(void* pMemory);   // 0x00000001414E8158
// iblis: differs the CRT free takes the block to release
#define STBI_FREE(p)  sub_00000001414E8158(p)
stbi_uc* stbi__gif_load_next(stbi__context* s, stbi__gif* g, int* comp, int req_comp, stbi_uc* two_back);   // 0x0000000140B82600

// stb_image: stbi__gif_load, loads the first frame of a GIF (every caller asks for req_comp 0, which LTCG folded in,
// so the format conversion is gone).
// 0x0000000140B82D80
void* stbi__gif_load(stbi__context* s, int* x, int* y, int* comp)
{
    const int req_comp = 0;
    stbi_uc* u = 0;
    stbi__gif g;
    memset(&g, 0, sizeof(g));

    u = stbi__gif_load_next(s, &g, comp, req_comp, 0);
    if (u == (stbi_uc*)s) u = 0;  // end of animated gif marker
    if (u) {
        *x = g.w;
        *y = g.h;
    }

    // free buffers needed for multiple frame loading;
    STBI_FREE(g.history);
    STBI_FREE(g.background);

    return u;
}
