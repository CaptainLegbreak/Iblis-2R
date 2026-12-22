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
extern "C" __m128 _mm_and_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_cmpeq_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int nImm);
extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" float _mm_cvtss_f32(__m128 a);
extern "C" int _mm_movemask_ps(__m128 a);

struct Transform_140761C50
{
    __m128 vPosition;   // 0x00
    float aRotation[4]; // 0x10 (unaligned)
};

struct Entry_140761C50
{
    int nIndex; // 0x00
    char pad04[0x198 - 0x04];
    unsigned short nGeneration; // 0x198
    char pad19A[0x1C0 - 0x19A];
};

struct Manager_140761C50
{
    char pad000[0x4CC];
    volatile int nLocked; // 0x4CC (volatile is non-original: keeps the load in eax)
    char pad4D0[0x5F8 - 0x4D0];
    Entry_140761C50* pEntries; // 0x5F8
    char pad600[0x604 - 0x600];
    int nEntryCount; // 0x604
};

struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8
extern const __m128 g_0000000141659BD0;        // 0x0000000141659BD0

int sub_0000000140761410(Entry_140761C50* pEntry, Manager_140761C50* pManager, const Transform_140761C50* pTransform); // 0x0000000140761410

// Sets the transform of the entry a handle names, when the handle is live and the transform is finite
// with a non-zero rotation; returns 0 otherwise.
// 0x0000000140761C50
int sub_0000000140761C50(unsigned long long nHandle, const Transform_140761C50* pTransform)
{
    unsigned short nTable = (unsigned short)(nHandle >> 48);
    if (0x800 <= nTable)
        return 0;
    Manager_140761C50* pManager = (*(Manager_140761C50***)&g_00000001419966F8)[nTable];
    if (!pManager)
        return 0;
    int nIndex = (int)nHandle;
    if ((unsigned int)nHandle == 0xFFFFFFFFu)
        return 0;
    if (nIndex < 0 || nIndex >= pManager->nEntryCount)
        return 0;
    if (pManager->pEntries[nIndex].nIndex != nIndex || (unsigned short)(nHandle >> 32) != AtA(pManager->pEntries, nIndex).nGeneration)
        return 0;

    const __m128 vMask = g_0000000141659BD0;
    __m128 vRotation = _mm_loadu_ps(pTransform->aRotation);
    if (_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(vRotation, vMask), vMask)))
        return 0;
    __m128 vSquare = _mm_mul_ps(vRotation, vRotation);
    vSquare = _mm_add_ps(vSquare, _mm_shuffle_ps(vSquare, vSquare, 0xB1));
    vSquare = _mm_add_ps(_mm_shuffle_ps(vSquare, vSquare, 0x4E), vSquare);
    if (!(_mm_cvtss_f32(vSquare) > 1.1754943508222875e-35f))
        return 0;
    if (_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(vMask, pTransform->vPosition), vMask)) & 7)
        return 0;
    if (pManager->nLocked)
        return 0;
    return sub_0000000140761410(&pManager->pEntries[nIndex], pManager, pTransform);
}
