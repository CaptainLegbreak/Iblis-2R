#include <emmintrin.h>

// What each value type is made of; 32 bytes each.
struct TypeTraits
{
    int nComponents;
    int nBytes;
    const char* pName;
    int nType;
    int nFlags;
    int nScalarType;
    int nVectorBase;
};
extern const TypeTraits g_000000014165B140[];   // 0x000000014165B140

// Names one register: its index, which file it is in, and its type.
struct Register
{
    int nBits;

    unsigned int Index() const { return nBits & 0x1FFFFF; }
    int File() const { return (nBits >> 21) & 3; }
    unsigned int Type() const { return (nBits >> 24) & 0x3F; }
};

#pragma pack(push, 1)
struct SplatInstruction
{
    unsigned char nOpcode;
    Register tDst;
    Register tSrc;
};
#pragma pack(pop)

struct Registers
{
    void* pUnknown0;
    void* pUnknown8;
    float** apFiles[4];
    unsigned int nCount;
};

struct Machine
{
    void* pUnknown0;
    void* pUnknown8;
    Registers* pRegisters;
};

static __forceinline void Splat2(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd = pDst + nCount * 2;
    const float* pEnd4 = pEnd - 8;
    while (pDst <= pEnd4)
    {
        const __m128 v = _mm_loadu_ps(pSrc);
        _mm_storeu_ps(pDst, _mm_unpacklo_ps(v, v));
        _mm_storeu_ps(pDst + 4, _mm_unpackhi_ps(v, v));
        pSrc += 4;
        pDst += 8;
    }
    while (pDst < pEnd)
    {
        const float f = *pSrc++;
        for (int i = 0; i < 2; ++i)
            *pDst++ = f;
    }
}

static __forceinline void Splat3(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd = pDst + nCount * 3;
    const float* pEnd4 = pEnd - 12;
    while (pDst <= pEnd4)
    {
        const __m128 v = _mm_loadu_ps(pSrc);
        __m128 r[2];
        r[0] = _mm_shuffle_ps(v, v, 0x40);
        r[1] = _mm_shuffle_ps(v, v, 0xA5);
        _mm_storeu_ps(pDst, r[0]);
        _mm_storeu_ps(pDst + 4, r[1]);
        _mm_storeu_ps(pDst + 8, _mm_shuffle_ps(v, v, 0xFE));
        pSrc += 4;
        pDst += 12;
    }
    while (pDst < pEnd)
    {
        const float f = *pSrc++;
        for (int i = 0; i < 3; ++i)
            *pDst++ = f;
    }
}

static __forceinline void Splat4(float* pDst, const float* pSrc, unsigned int nCount)
{
    const float* pEnd = pDst + nCount * 4;
    const float* pEnd4 = pEnd - 16;
    while (pDst <= pEnd4)
    {
        const __m128 v = _mm_loadu_ps(pSrc);
        __m128 r[3];
        r[0] = _mm_shuffle_ps(v, v, 0x00);
        r[1] = _mm_shuffle_ps(v, v, 0x55);
        r[2] = _mm_shuffle_ps(v, v, 0xAA);
        _mm_storeu_ps(pDst, r[0]);
        _mm_storeu_ps(pDst + 4, r[1]);
        _mm_storeu_ps(pDst + 8, r[2]);
        _mm_storeu_ps(pDst + 12, _mm_shuffle_ps(v, v, 0xFF));
        pSrc += 4;
        pDst += 16;
    }
    while (pDst < pEnd)
    {
        _mm_storeu_ps(pDst, _mm_set1_ps(*pSrc++));
        pDst += 4;
    }
}

static __forceinline unsigned int IndexOf(int nBits)
{
    return nBits & 0x1FFFFF;
}

static __forceinline unsigned int FileOf(int nBits)
{
    return (nBits >> 21) & 3;
}

static __forceinline unsigned int TypeOf(int nBits)
{
    return (nBits >> 24) & 0x3F;
}

static __forceinline unsigned int CountOf(const Registers* pRegisters, int nFile)
{
    if ((unsigned int)(nFile + 1) >= 3)
        return pRegisters->nCount;
    return 1;
}

// Runs the instruction that repeats one value over all components of a vector, for each particle of the page.
// 0x0000000140ED5F90
void sub_0000000140ED5F90(const Machine* pMachine, const SplatInstruction* pInstruction)
{
            const unsigned int nSrcFile = FileOf(pInstruction->tSrc.nBits);
            const unsigned int nDstFile = FileOf(pInstruction->tDst.nBits);
            const Registers* pRegisters = pMachine->pRegisters;
            const unsigned int nType = TypeOf(pInstruction->tDst.nBits);
            float* pDst = pRegisters->apFiles[nDstFile][IndexOf(pInstruction->tDst.nBits)];
            const unsigned int nCount = CountOf(pRegisters, nDstFile);
            const unsigned int nSrcIndex = IndexOf(pInstruction->tSrc.nBits);
            float* const* ppSrc = pRegisters->apFiles[nSrcFile];
            const float* pSrc = ppSrc[nSrcIndex];
    switch (g_000000014165B140[nType].nComponents)
    {
    case 2:
        Splat2(pDst, pSrc, nCount);
        break;
    case 3:
        Splat3(pDst, pSrc, nCount);
        break;
    case 4:
        Splat4(pDst, pSrc, nCount);
        break;
    }
}
