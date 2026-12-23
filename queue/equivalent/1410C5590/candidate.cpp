// Expands a run of single floats in place into RGBA vectors (x, x, x, 1), working from the end so the source is
// read before it is overwritten: scalar until the source is 16-byte aligned, four at a time with DirectXMath, then
// the scalar remainder.
#define NDEBUG
#include <DirectXMath.h>

using namespace DirectX;

// 0x00000001410C5590
void sub_00000001410C5590(float* pBuffer, unsigned int nCount)
{
    const float* pSrc = pBuffer + nCount;
    float* pDst = pBuffer + nCount * 4;
    if (!((uintptr_t)pBuffer & 0xF))
    {
        while (((uintptr_t)pSrc & 0xF) && pDst > pBuffer)
        {
            float fValue = *--pSrc;
            pDst -= 4;
            pDst[0] = fValue;
            pDst[1] = fValue;
            pDst[2] = fValue;
            pDst[3] = 1.0f;
        }
        pDst -= 16;
        pSrc -= 4;
        if (pDst >= pBuffer)
        {
            const XMVECTOR vSelect = XMLoadInt4A(g_XMSelect1110.u);
            const XMVECTOR vOne = XMLoadInt4A(reinterpret_cast<const uint32_t*>(&g_XMIdentityR3));
            do
            {
                XMVECTOR v = XMLoadFloat4(reinterpret_cast<const XMFLOAT4*>(pSrc));
                pSrc -= 4;
                XMVECTOR v0 = _mm_or_ps(_mm_and_ps(XMVectorSplatX(v), vSelect), vOne);
                XMVECTOR v1 = _mm_or_ps(_mm_and_ps(XMVectorSplatY(v), vSelect), vOne);
                XMVECTOR v2 = _mm_or_ps(_mm_and_ps(XMVectorSplatZ(v), vSelect), vOne);
                XMVECTOR v3 = _mm_or_ps(_mm_and_ps(XMVectorSplatW(v), vSelect), vOne);
                XMStoreFloat4(reinterpret_cast<XMFLOAT4*>(pDst), v0);
                XMStoreFloat4(reinterpret_cast<XMFLOAT4*>(pDst + 4), v1);
                XMStoreFloat4(reinterpret_cast<XMFLOAT4*>(pDst + 8), v2);
                XMStoreFloat4(reinterpret_cast<XMFLOAT4*>(pDst + 12), v3);
                pDst -= 16;
            } while (pDst >= pBuffer);
        }
        pDst += 16;
        pSrc += 4;
    }
    while (pDst > pBuffer)
    {
        float fValue = *--pSrc;
        pDst -= 4;
        pDst[0] = fValue;
        pDst[1] = fValue;
        pDst[2] = fValue;
        pDst[3] = 1.0f;
    }
}
