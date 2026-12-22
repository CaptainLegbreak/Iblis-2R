// The STL's merge (VS2017 _Merge_unchecked) over two sorted ranges of object pointers into dest, ordered by the
// 64-bit key at +0x130 (larger first), then by the name at +0x10; the tails are copied with memcpy.
#include <string.h>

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
struct Object_1404CB1A0
{
    char unk0x00[0x10];
    char szName[0x130 - 0x10]; // 0x10
    unsigned long long nKey;   // 0x130
};

// non-original: strcmp's comparison loop
inline int StrCmp_1404CB1A0(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    int nRight = (unsigned char)*szRight++;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*szLeft++;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft - nRight;
}

struct Order_1404CB1A0
{
    bool operator()(const Object_1404CB1A0* const& pLeft, const Object_1404CB1A0* const& pRight) const
    {
        if (pLeft->nKey != pRight->nKey)
            return pLeft->nKey >= pRight->nKey;
        return StrCmp_1404CB1A0(pLeft->szName, pRight->szName) < 0;
    }
};

template <class T>
inline T** Copy_1404CB1A0(T** pFirst, T** pLast, T** pDest)
{
    const unsigned long long nCount = pLast - pFirst;
    memcpy(pDest, pFirst, nCount * sizeof(T*));
    return (&At4(pDest, nCount));
}

// 0x00000001404CB1A0
Object_1404CB1A0** sub_00000001404CB1A0(Object_1404CB1A0** _First1, Object_1404CB1A0** _Last1, Object_1404CB1A0** _First2, Object_1404CB1A0** _Last2, Object_1404CB1A0** _Dest, Order_1404CB1A0 _Pred)
{
    if (_First1 != _Last1 && _First2 != _Last2)
    {
        for (;;)
        {
            if (_Pred(*_First2, *_First1))
            {
                *_Dest = *_First2;
                ++_Dest;
                if (++_First2 == _Last2)
                    break;
            }
            else
            {
                *_Dest = *_First1;
                ++_Dest;
                if (++_First1 == _Last1)
                    break;
            }
        }
    }
    _Dest = Copy_1404CB1A0(_First1, _Last1, _Dest);
    return Copy_1404CB1A0(_First2, _Last2, _Dest);
}
