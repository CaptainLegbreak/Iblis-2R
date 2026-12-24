extern "C" void __cpuid(int aInfo[4], int nFunction);
#pragma intrinsic(__cpuid)

typedef void (*Routine_140B79BB0)();

void stbi__idct_block();   // 0x0000000140B76000
void stbi__YCbCr_to_RGB_row();   // 0x0000000140B797E0
void stbi__resample_row_hv_2();   // 0x0000000140B794E0
void stbi__idct_simd();   // 0x0000000140B76620
void stbi__YCbCr_to_RGB_simd();   // 0x0000000140B79910
void stbi__resample_row_hv_2_simd();   // 0x0000000140B795A0

struct Context_140B79BB0
{
    char aUnk0000[0x4870];
    Routine_140B79BB0 pfnFirst;             // 0x4870
    Routine_140B79BB0 pfnSecond;            // 0x4878
    Routine_140B79BB0 pfnThird;             // 0x4880
};

// Picks the context's three routines: the plain versions, or the SSE2 versions when the CPU reports SSE2.
// 0x0000000140B79BB0
void sub_0000000140B79BB0(Context_140B79BB0* pContext)
{
    pContext->pfnFirst = stbi__idct_block;
    pContext->pfnSecond = stbi__YCbCr_to_RGB_row;
    pContext->pfnThird = stbi__resample_row_hv_2;

    int aInfo[4];
    __cpuid(aInfo, 1);
    if (aInfo[3] & (1 << 26))
    {
        pContext->pfnFirst = stbi__idct_simd;
        pContext->pfnSecond = stbi__YCbCr_to_RGB_simd;
        pContext->pfnThird = stbi__resample_row_hv_2_simd;
    }
}
