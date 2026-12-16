extern "C" void __cpuid(int aInfo[4], int nFunction);
#pragma intrinsic(__cpuid)

typedef void (*Routine_140BF47A0)();

void sub_0000000140BF0BF0();   // 0x0000000140BF0BF0
void sub_0000000140BF43D0();   // 0x0000000140BF43D0
void sub_0000000140BF40D0();   // 0x0000000140BF40D0
void sub_0000000140BF1210();   // 0x0000000140BF1210
void sub_0000000140BF4500();   // 0x0000000140BF4500
void sub_0000000140BF4190();   // 0x0000000140BF4190

struct Context_140BF47A0
{
    char aUnk0000[0x4870];
    Routine_140BF47A0 pfnFirst;             // 0x4870
    Routine_140BF47A0 pfnSecond;            // 0x4878
    Routine_140BF47A0 pfnThird;             // 0x4880
};

// Picks the context's three routines: the plain versions, or the SSE2 versions when the CPU reports SSE2.
// 0x0000000140BF47A0
void sub_0000000140BF47A0(Context_140BF47A0* pContext)
{
    pContext->pfnFirst = sub_0000000140BF0BF0;
    pContext->pfnSecond = sub_0000000140BF43D0;
    pContext->pfnThird = sub_0000000140BF40D0;

    int aInfo[4];
    __cpuid(aInfo, 1);
    if (aInfo[3] & (1 << 26))
    {
        pContext->pfnFirst = sub_0000000140BF1210;
        pContext->pfnSecond = sub_0000000140BF4500;
        pContext->pfnThird = sub_0000000140BF4190;
    }
}
