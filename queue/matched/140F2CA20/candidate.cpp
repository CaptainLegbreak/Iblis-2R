struct Vec3i_140F2CA20 { int v[3]; };
struct IdArray_140F2CA20 { unsigned int* pData; };
struct FloatArray_140F2CA20 { float* pData; };

// 0x0000000140F2CA20
void sub_0000000140F2CA20(const Vec3i_140F2CA20* pFrom, const Vec3i_140F2CA20* pTo,
                          const IdArray_140F2CA20* pIds, const FloatArray_140F2CA20* pWeights,
                          Vec3i_140F2CA20* pOut, unsigned int nCount, int bInterpolate)
{
    if (!bInterpolate)
    {
        for (unsigned int i = 0; i < nCount; ++i)
            pOut[i] = pFrom[pIds->pData[i]];
    }
    else
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            unsigned long long nId = pIds->pData[i];
            float t = pWeights->pData[i];
            Vec3i_140F2CA20 r;
            for (int k = 0; k < 3; ++k)
                r.v[k] = (int)((float)(pTo[nId].v[k] - pFrom[nId].v[k]) * t + (float)pFrom[nId].v[k]);
            pOut[i] = r;
        }
    }
}
