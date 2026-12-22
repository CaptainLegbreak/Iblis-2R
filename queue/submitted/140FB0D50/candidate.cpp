struct Vec3i_140FB0D50 { int v[3]; };
struct IdArray_140FB0D50 { unsigned int* pData; };
struct FloatArray_140FB0D50 { float* pData; };

// 0x0000000140FB0D50
void sub_0000000140FB0D50(const Vec3i_140FB0D50* pFrom, const Vec3i_140FB0D50* pTo,
                          const IdArray_140FB0D50* pIds, const FloatArray_140FB0D50* pWeights,
                          Vec3i_140FB0D50* pOut, unsigned int nCount, int bInterpolate)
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
            Vec3i_140FB0D50 r;
            for (int k = 0; k < 3; ++k)
                r.v[k] = (int)((float)(pTo[nId].v[k] - pFrom[nId].v[k]) * t + (float)pFrom[nId].v[k]);
            pOut[i] = r;
        }
    }
}
