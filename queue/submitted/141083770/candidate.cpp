// iblis: std:c++17

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern int g_0000000141D38140;   // 0x0000000141D38140

#include <xmmintrin.h>
struct Unk140950E60Quat
{
    float x, y, z, w;
};
typedef __declspec(align(16)) Unk140950E60Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141D38130;   // 0x0000000141D38130

struct Vec4_141083770 { float x, y, z, w; };

struct StridedArray_141017250
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Vec4_141083770& At(unsigned int i) { return *(Vec4_141083770*)(pData + i * nStride); }
    __forceinline bool IsContiguous() const { return nStride == sizeof(Vec4_141083770) || (nStride == 0 && nCount == 1); }
};

// Fills n vectors with one value, four at a time when the place is aligned.
__forceinline void Fill(void* pData, __m128 vValue, unsigned int n)
{
    __m128* p = (__m128*)pData;
    __m128* pEnd = (__m128*)((char*)p + n * 16);
    __m128* const pLast = pEnd;
    if (((unsigned long long)p & 0xF) == 0)
    {
        pEnd -= 4;
        while (p <= pEnd)
        {
            _mm_storeu_ps((float*)&p[0], vValue);
            _mm_storeu_ps((float*)&p[1], vValue);
            _mm_storeu_ps((float*)&p[2], vValue);
            _mm_storeu_ps((float*)&p[3], vValue);
            p += 4;
        }
        while (p < pLast)
        {
            _mm_storeu_ps((float*)p, vValue);
            ++p;
        }
    }
    else
    {
        while (p < pLast)
        {
            _mm_storeu_ps((float*)p, vValue);
            ++p;
        }
    }
}

struct Element_141083770
{
    int nId;                                // 0x00
    int nUsage;                             // 0x04
    int unk0x08[3];                         // 0x08
};

struct Layout_141083770
{
    char unk0x00[0x08];
    Element_141083770* pElements;           // 0x08
    unsigned int nElements;                 // 0x10

    char unk0x14[0x78 - 0x14];
    Element_141083770* pSlots;              // 0x78
    unsigned int nSlots;                    // 0x80
};

__forceinline unsigned int Find(const Layout_141083770* p, int nId)
{
    for (unsigned int i = 0; i < p->nElements; ++i)
    {
        if (nId == p->pElements[i].nId)
            return i;
    }
    return g_0000000141D38140;
}

struct Shader_141083770
{
    char unk0x00[0x10];
    void* pProgram;                         // 0x10
    char unk0x18[0x38 - 0x18];
    Layout_141083770* pLayout;              // 0x38
};

struct View_141083770
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;

    const Vec4_141083770& At(unsigned int i) const { return *(const Vec4_141083770*)(pData + i * nStride); }
    View_141083770(const StridedArray_141017250& t, unsigned int nFirst, unsigned int n) : pData(nullptr), nCount(0), nStride(0)
    {
        unsigned int nS = t.nStride;
        if (nS - 1 > 14)
        {
            pData = t.pData + nS * nFirst;
            // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
            VanishingLoop(1);
            nCount = n;
            nStride = nS;
        }
    }

};

struct Buffers_141083770
{
    char unk0x00[0x38];
    Layout_141083770* pLayout;              // 0x38
    char* pStreams;                         // 0x40
    char unk0x48[0x4C - 0x48];
    unsigned int nStreamStride;             // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nCount;                    // 0x54

};

struct Source_141083770
{
    char unk0x00[0x98];
    Shader_141083770* pShader;              // 0x98
    char unk0xA0[0xB0 - 0xA0];
    Buffers_141083770* pBuffers;            // 0xB0
};

// Copies one vector attribute, named by its slot in the shader's layout, from the source's buffers to the array; the
// array is filled with the default when the attribute isn't there.
// 0x0000000141083770
void sub_0000000141083770(StridedArray_141017250* pOut, unsigned int nSlot, const Source_141083770* pSource)
{
    Shader_141083770* pShader = pSource->pShader;
    if (pShader && pShader->pProgram)
    {
        Buffers_141083770* pBuffers = pSource->pBuffers;
        if (pBuffers)
        {
            Layout_141083770* pLayout = pShader->pLayout;
            if (nSlot < pLayout->nSlots)
            {
                Layout_141083770* const& pActual = pBuffers->pLayout;
                unsigned int i = Find(pActual, pLayout->pSlots[nSlot].nId);
                if (i != g_0000000141D38140 && pActual->pElements[i].nUsage == 0x24)
                {
                    View_141083770 tView(*(StridedArray_141017250*)(pBuffers->pStreams + i * pBuffers->nStreamStride), pBuffers->nFirst, pBuffers->nCount);
                    if (tView.pData && tView.nCount)
                    {
                        for (unsigned int j = 0; j < pOut->nCount; ++j)
                            pOut->At(j) = tView.At(j);
                        return;
                    }
                }
            }
        }
    }
    if (pOut->IsContiguous())
        Fill(pOut->pData, _mm_load_ps(&g_0000000141D38130.x), pOut->nCount);
}
