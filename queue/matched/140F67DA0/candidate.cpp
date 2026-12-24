extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Vec3_140F67DA0
{
    float x;
    float y;
    float z;
};

// A strided view over 12-byte vectors.
struct View_140F67DA0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// Copies the source vectors into the destination view: one memcpy when both are packed, else one at a time.
// 0x0000000140F67DA0
void sub_0000000140F67DA0(View_140F67DA0* pDest, const View_140F67DA0* pSource)
{
    if (!pSource->pData || !pSource->nCount || !pDest->pData || !pDest->nCount)
        return;
    if (pSource->nStride == pDest->nStride && pDest->nStride == sizeof(Vec3_140F67DA0))
    {
        memcpy(pDest->pData, pSource->pData, (unsigned int)(pDest->nCount * sizeof(Vec3_140F67DA0)));
        return;
    }
    for (unsigned int i = 0; i < pDest->nCount; ++i)
    {
        const Vec3_140F67DA0 tValue = *(const Vec3_140F67DA0*)(pSource->pData + i * pSource->nStride);
        *(Vec3_140F67DA0*)(pDest->pData + i * pDest->nStride) = tValue;
    }
}
