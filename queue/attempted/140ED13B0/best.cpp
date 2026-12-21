// Writes the length of each 4-float vector (SSE: four at a time with a 4x4 transpose, then one at a time).
// 0x0000000140ED13B0
float* sub_0000000140ED13B0(float* pOut, unsigned int nOutStride, const float* pIn, unsigned int nInStride, unsigned int nCount)
{
    float* pEnd = (float*)((char*)pOut + nOutStride * nCount);
    for (; pOut < pEnd; pOut = (float*)((char*)pOut + nOutStride), pIn = (const float*)((const char*)pIn + nInStride))
    {
        float f = 0.0f + pIn[0] * pIn[0] + pIn[1] * pIn[1] + pIn[2] * pIn[2] + pIn[3] * pIn[3];
        *pOut = f;
    }
    return pOut;
}
