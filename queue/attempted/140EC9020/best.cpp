// Best-effort source: scalar form of the SSE float conversion loop.
// The original is a compiler-vectorized 3-wide float loop (SSE minps/maxps
// clamp + round + scale) with a tail-call to 0x140ED3860 for edx == 0xc.
struct Ctx_140EC9020 { char pad[0x100]; };
void sub_0000000140ED3860(Ctx_140EC9020* pThis, void* pDst, int nCount, int nStride, void* pSrc);   // 0x0000000140ED3860

// 0x0000000140EC9020
void sub_0000000140EC9020(void* pDst, int nItemSize, void* pSrc, int nSrcStride, int nCount, int nDstStride, int nFlag)
{
    if (nItemSize == 0xc)
    {
        sub_0000000140ED3860((Ctx_140EC9020*)0, pDst, nSrcStride * 3, nDstStride, pSrc);
        return;
    }
    char* pOut = (char*)pDst;
    char* pIn = (char*)pSrc;
    long long nTotal = (long long)nItemSize * nSrcStride;
    char* pEnd = pOut + nTotal;
    if (pOut >= pEnd)
        return;
    do
    {
        char* q = pOut;
        char* s = pIn;
        for (int k = 0; k < 3; ++k)
        {
            float v = *(float*)s;
            s += 4;
            // clamp, round, convert and store
            if (v > 1.0f) v = 1.0f;
            if (v < 0.0f) v = 0.0f;
            *(float*)q = v;
            q += 4;
        }
        pIn += nDstStride;
        pOut += nItemSize;
    } while (pOut < pEnd);
}
