template<class T, class I> __forceinline T& At1(T* p, I i) { return p[i]; }
template<class T, class I> __forceinline T& At2(I i, T* p) { return p[i]; }
template<class T, class I> __forceinline T& At3(T* const& p, const I& i) { return p[i]; }
template<class T, class I> __forceinline T& At4(T* p, I i) { return *(T*)((unsigned long long)p + i * sizeof(T)); }
template<class T, class I> __forceinline T& At5(T* p, I i) { return *(T*)(i * sizeof(T) + (unsigned long long)p); }
template<class T, class I> __forceinline T& At6(T* p, I i) { T* q = p; q += i; return *q; }
template<class T, class I> __forceinline T& At7(T* p, I i) { const unsigned long long n = i * sizeof(T); return *(T*)((char*)p + n); }
template<class T, class I> __forceinline T& At8(T* p, I i) { const long long n = (long long)i; T* const q = p; return *(n + q); }
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& At9(T* p, I i) { AtS<T> s = { p }; return s[i]; }
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
template<class T, class I> __forceinline T& AtB(T* p, I i) { long long n = (long long)i; long long& r = n; return p[r]; }
template<class T, class I> __forceinline T& AtC(T* p, I i) { T* q = p; T*& r = q; return r[i]; }
template<class T, class I> __forceinline T& AtD(T* p, I i) { const T* q = p + i; return *(T*)q; }
template<class T, class I> __forceinline T& AtE(T* p, I i) { return *(T*)((char*)p - (-(long long)i * (long long)sizeof(T))); }
template<class T, class I> __forceinline T& AtF(T* p, I i) { union { T* q; unsigned long long n; } u; u.q = p; u.n += i * sizeof(T); return *u.q; }
template<class T, class I> __forceinline T& AtG(T* const& p, const I& i) { T* q = p; I n = i; return q[n]; }
template<class T, class I> __forceinline T& AtH(T* const& p, const I& i) { I n = i; T* q = p; return q[n]; }
template<class T, class I> struct AtP { T* b; I n; };
template<class T, class I> struct AtQ { I n; T* b; };
template<class T, class I> __forceinline T& AtI(T* p, I i) { AtP<T, I> s; s.b = p; s.n = i; const AtP<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtJ(T* p, I i) { AtQ<T, I> s; s.n = i; s.b = p; const AtQ<T, I>& r = s; return r.b[r.n]; }
template<class T, class I> __forceinline T& AtK(T* p, I i) { AtS<I> s; I n = i; s.b = &n; return p[*s.b]; }
template<class T, class I> __forceinline T& AtL(T* p, I i) { AtS<T> s; s.b = p; AtS<T>& r = s; r.b += i; return *r.b; }
template<class T, class I> __forceinline T& AtM(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; const long long n = (long long)i; const long long& k = n; return r.b[k]; }
template<class T, class I> __forceinline T& AtN(T* p, I i) { T* const* pp = &p; const I* pi = &i; return (*pp)[*pi]; }
template<class T, class I> __forceinline T& AtO(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>* r = &s; return *(T*)((unsigned long long)i * sizeof(T) + (unsigned long long)r->b); }
template<class T, class I> __forceinline T& AtR(T* p, I i) { AtS<T> s; s.b = p; T*& r = s.b; return r[i]; }
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};
extern "C" __m128 _mm_set_ps1(float fValue);
extern "C" void _mm_storeu_ps(float* pDest, __m128 tValue);

struct Vec4_141047D00
{
    float x;
    float y;
    float z;
    float w;
};

// A float value stack whose top values are read as one vector of 1 to 4 components.
struct FloatStack_141047D00
{
    char pad00[0x14];
    int nComponents; // 0x14
    char pad18[0x10];
    float* pValues;    // 0x28
    unsigned int nTop; // 0x30

    Vec4_141047D00 GetTop();
};

// Reads the top nComponents values as a vector: one value is splatted, two are repeated, three get w = 0.
// 0x0000000141047D00
Vec4_141047D00 FloatStack_141047D00::GetTop()
{
    Vec4_141047D00 tResult;
    if (nComponents == 1)
    {
        _mm_storeu_ps(&tResult.x, _mm_set_ps1(pValues[nTop - 1]));
        return tResult;
    }
    unsigned int nTop1 = nTop - 1;
    unsigned int nTop2 = nTop - 2;
    if (nComponents == 2)
    {
        tResult.x = pValues[nTop2];
        tResult.y = pValues[nTop1];
        tResult.z = pValues[nTop2];
        tResult.w = pValues[nTop1];
        return tResult;
    }
    unsigned int nTop3 = nTop - 3;
    if (nComponents == 3)
    {
        tResult.x = pValues[nTop3];
        tResult.y = pValues[nTop2];
        tResult.z = pValues[nTop1];
        tResult.w = 0.0f;
        return tResult;
    }
    tResult.x = AtI(pValues, nTop - 4);
    tResult.y = pValues[nTop3];
    tResult.z = pValues[nTop2];
    tResult.w = pValues[nTop1];
    return tResult;
}
