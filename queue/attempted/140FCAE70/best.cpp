#include <iso646.h>
struct Vec4_140FCAE70
{
    float x, y, z, w;
};

void sub_00000001410412C0(void* pData, unsigned int nCount);   // 0x00000001410412C0

static inline void Set(Vec4_140FCAE70& v, float f) { v.x = f; v.y = f; v.z = f; v.w = 1.0f; }

struct Stream_140FCAE70;
struct Range { void* p; unsigned int n; Range(const Stream_140FCAE70& t); Range(void* a, unsigned int b) : p(a), n(b) {} };
static inline void Pass(const Range& t) { sub_00000001410412C0(t.p, t.n); }
static inline void Pass2(Range t) { sub_00000001410412C0(t.p, t.n); }
static inline void Pass3(Range&& t) { sub_00000001410412C0(t.p, t.n); }

// Values that lie a fixed step apart.
struct Stream_140FCAE70
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    void* Data() const { return pData; }
    unsigned int Count() const { return nCount; }
    unsigned char* operator[](unsigned int i) const { return pData + i * nStride; }
    Range Get() const { return Range(pData, nCount); }
    void Finish() const { sub_00000001410412C0(pData, nCount); }
};


static inline void Finish2(void* p, unsigned int n) { sub_00000001410412C0(p, n); }
static inline void Finish(const Stream_140FCAE70& t) { sub_00000001410412C0(t.pData, t.nCount); }

inline Range::Range(const Stream_140FCAE70& t) : p(t.pData), n(t.nCount) {}

struct Sampler_140FCAE70
{
    void* p00;                              // 0x00
    char tSource[0x48];                     // 0x08
    int nKind;                              // 0x50
    int n54;
    bool bFast;                             // 0x58
    char pad59[0x17];
    void (*apfnFast[1])(void* pSource, const void* pFrom, void* pTo, unsigned int nCount);   // 0x70

    void sub_00000001410427B0(Vec4_140FCAE70& vOut, const void* pAt, int nMode) const;   // 0x00000001410427B0
    float sub_0000000141043180(const void* pAt, int nMode) const;   // 0x0000000141043180
    void sub_0000000141043AB0(Vec4_140FCAE70& vOut, const void* pAt, int nMode) const;   // 0x0000000141043AB0
    void sub_00000001410444F0(Vec4_140FCAE70& vOut, const void* pAt, int nMode) const;   // 0x00000001410444F0
    void sub_0000000141044C80(Vec4_140FCAE70& vOut, const void* pAt, int nMode) const;   // 0x0000000141044C80

    void Get(Vec4_140FCAE70& v, const void* pAt, int nMode) const
    {
        if (nKind == 6 or nKind == 7)
            sub_00000001410444F0(v, pAt, nMode);
        else if (nKind == 0x21)
            sub_00000001410427B0(v, pAt, nMode);
        else if (nKind == 0x1E)
            sub_0000000141044C80(v, pAt, nMode);
        else
            sub_0000000141043AB0(v, pAt, nMode);
    }

    void Sample(const Stream_140FCAE70* pFrom, const Stream_140FCAE70* pTo, int nMode) const;
};

// Samples at every place of the first stream into the second: all at once where both are packed, else one by one.
// 0x0000000140FCAE70
void Sampler_140FCAE70::Sample(const Stream_140FCAE70* pFrom, const Stream_140FCAE70* pTo, int nMode) const
{
    if (pFrom->nStride == 8 && pTo->nStride == 16 && (((unsigned long long)pFrom->pData | (unsigned long long)pTo->pData) & 0xF) == 0 && bFast && apfnFast[nMode])
    {
        apfnFast[nMode]((void*)tSource, pFrom->pData, pTo->pData, pTo->nCount);
        if (nKind == 0x1C)
            {
            Pass3(Range(*pTo));
            }
        return;
    }
    Vec4_140FCAE70 v;
    if (nKind != 0x1C)
    {
        for (unsigned int i = 0; i < pTo->nCount; ++i)
        {
            const void* const pAt = pFrom->pData + i * pFrom->nStride;
            Get(v, pAt, nMode);
            *(Vec4_140FCAE70*)(pTo->pData + i * pTo->nStride) = v;
        }
    }
    else
    {
        unsigned int i = 0;
        if (pTo->nCount)
        {
            v.w = 1.0f;
            do
            {
                const float f = sub_0000000141043180(pFrom->pData + i * pFrom->nStride, nMode);
                v.x = f;
                v.y = f;
                v.z = f;
                *(Vec4_140FCAE70*)(pTo->pData + i * pTo->nStride) = v;
            }
            while (++i < pTo->nCount);
        }
    }
}
