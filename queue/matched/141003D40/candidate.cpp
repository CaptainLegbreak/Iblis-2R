// iblis: std:c++17

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;
extern "C" __m128 _mm_loadu_ps(float const* pSource);
extern "C" void _mm_storeu_ps(float* pDest, __m128 vValue);

struct Vec4 { float x, y, z, w; };
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);

struct StridedArray_140F92F80
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Vec4& At(unsigned int i) { return *(Vec4*)(pData + i * nStride); }
    void Set(unsigned int i, const Vec4& v) { *(Vec4*)(pData + i * nStride) = v; }
    void Set2(unsigned int i, Vec4 v) { *(Vec4*)(pData + i * nStride) = v; }
};
void sub_0000000140F92F80(StridedArray_140F92F80* pArray);   // 0x0000000140F92F80

struct Element_141003D40
{
    int nId;                                // 0x00
    int nUsage;                             // 0x04
    int unk0x08[3];                         // 0x08
};

struct Layout_141003D40
{
    char unk0x00[0x08];
    Element_141003D40* pElements;           // 0x08
    unsigned int nElements;                 // 0x10

    __forceinline unsigned int Find(const int& nId) const
    {
        for (unsigned int i = 0; i < nElements; ++i)
        {
            if (nId == pElements[i].nId)
                return i;
        }
        return g_0000000141C48F60;
    }
    __forceinline unsigned int Find(const Element_141003D40& t) const
    {
        for (unsigned int i = 0; i < nElements; ++i)
        {
            if (t.nId == pElements[i].nId)
                return i;
        }
        return g_0000000141C48F60;
    }
    char unk0x14[0x78 - 0x14];
    Element_141003D40* pSlots;              // 0x78
    unsigned int nSlots;                    // 0x80
};

__forceinline unsigned int Find(const Layout_141003D40* p, const int& nId, int)
{
    for (unsigned int i = 0; i < p->nElements; ++i)
    {
        if (nId == p->pElements[i].nId)
            return i;
    }
    return g_0000000141C48F60;
}
__forceinline unsigned int Find(const Layout_141003D40* p, int nId)
{
    for (unsigned int i = 0; i < p->nElements; ++i)
    {
        if (nId == p->pElements[i].nId)
            return i;
    }
    return g_0000000141C48F60;
}

struct Shader_141003D40
{
    char unk0x00[0x10];
    void* pProgram;                         // 0x10
    char unk0x18[0x38 - 0x18];
    Layout_141003D40* pLayout;              // 0x38
};

struct View
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;

    const Vec4& At(unsigned int i) const { return *(const Vec4*)(pData + i * nStride); }
    View(const StridedArray_140F92F80& t, unsigned int nFirst, unsigned int n) : pData(nullptr), nCount(0), nStride(0)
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

    bool IsValid() const { return pData && nCount; }
    bool IsEmpty() const { return !pData ? true : nCount == 0; }
    View() {} 
};

struct Buffers_141003D40
{
    char unk0x00[0x38];
    Layout_141003D40* pLayout;              // 0x38
    char* pStreams;                         // 0x40
    char unk0x48[0x4C - 0x48];
    unsigned int nStreamStride;             // 0x4C
    unsigned int nFirst;                    // 0x50
    unsigned int nCount;                    // 0x54

    View GetView(unsigned int i) const { return View(Stream(i), nFirst, nCount); }
    const StridedArray_140F92F80& Stream(unsigned int i) const { return *(const StridedArray_140F92F80*)(pStreams + i * nStreamStride); }
};

struct Source_141003D40
{
    char unk0x00[0x98];
    Shader_141003D40* pShader;              // 0x98
    char unk0xA0[0xB0 - 0xA0];
    Buffers_141003D40* pBuffers;            // 0xB0
};

// Copies one vector attribute, named by its slot in the shader's layout, from the source's buffers to the array; the
// array is cleared when the attribute isn't there.
// 0x0000000141003D40
void sub_0000000141003D40(StridedArray_140F92F80* pOut, unsigned int nSlot, const Source_141003D40* pSource)
{
    Shader_141003D40* pShader = pSource->pShader;
    if (pShader && pShader->pProgram)
    {
        Buffers_141003D40* pBuffers = pSource->pBuffers;
        if (pBuffers)
        {
            Layout_141003D40* pLayout = pShader->pLayout;
            if (nSlot < pLayout->nSlots)
            {
                Layout_141003D40* const& pActual = pBuffers->pLayout;
                unsigned int i = Find(pActual, pLayout->pSlots[nSlot].nId);
                if (i != g_0000000141C48F60 && pActual->pElements[i].nUsage == 0x22)
                {
                    View tView(*(StridedArray_140F92F80*)(pBuffers->pStreams + i * pBuffers->nStreamStride), pBuffers->nFirst, pBuffers->nCount);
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
    sub_0000000140F92F80(pOut);
}
