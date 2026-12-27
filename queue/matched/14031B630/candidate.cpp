// The Debug build's source for this function (Iblis-2R-Debug 0x140DA1D20) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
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
namespace dbg_1409A5630 {
static __forceinline int sub_00000001409A5630(int nArg1, int nArg2)
{
    return nArg1 * 16 + nArg2;
}

}
namespace dbg_1419F3510 {
extern int g_dwBitMasks[];   // 0x0000000141578EC0

static __forceinline int sub_00000001419F3510(unsigned char* pArg1, int nArg2)
{
    return AtE(pArg1, nArg2 >> 3) & AtE(((unsigned int*)g_dwBitMasks), nArg2 & 7);
}

}
namespace dbg_1409A5180 {
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001409A5630(int a0, int a1) { return dbg_1409A5630::sub_00000001409A5630(a0, a1); }
static __forceinline int sub_00000001419F3510(unsigned char* a0, int a1) { return dbg_1419F3510::sub_00000001419F3510((unsigned char*)a0, a1); }

static __forceinline int sub_00000001409A5180(void** hQuestRecord, int nArg2, int nArg3)
{
    D2_ASSERT(hQuestRecord != nullptr);
    void** pLocal1 = hQuestRecord;
    int nLocal2 = sub_00000001409A5630(nArg2, nArg3);
    void* pLocal3 = *pLocal1;
    return sub_00000001419F3510((unsigned char*)pLocal3, nLocal2) ? 1 : 0;
}
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
struct Object_140DA1D20;
struct Object_140DA1D20
{
    int n00;                                // 0x00
    char _unk0x04[0xF];
    unsigned char n13;                      // 0x13
    unsigned char n14;                      // 0x14
    unsigned char n15;                      // 0x15
    char _unk0x16[0x2DA];
    int eFilter;                            // 0x2F0
};

static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }

// 0x000000014031B630
void QUESTS_RefreshStatus(Object_140DA1D20* pQuest, unsigned char* pArg2, void* pArg3)
{
    int nLocal1 = sub_00000001409A5180(pArg3, pQuest->eFilter, 14);
    if (pQuest->n14 >= pQuest->n15)
    {
        if (sub_00000001409A5180(pArg3, pQuest->eFilter, 13) == 1)
        {
            D2_ASSERT(pQuest->eFilter < (41));
            if (pQuest->eFilter < 41)
                *pArg2 = pQuest->n13;
        }
        else if (pQuest->n00 == 4 && nLocal1 != 0)
        {
            if (pQuest->n14 == 6)
                *pArg2 = 12;
            else
                *pArg2 = pQuest->n13;
        }
        else if (pQuest->n00 == 10)
        {
            if (pQuest->n13 == 4)
                *pArg2 = pQuest->n13;
            else
                *pArg2 = 12;
        }
        else
            *pArg2 = 12;
        return;
    }
    if (nLocal1 != 0)
    {
        *pArg2 = 12;
        return;
    }
    if (pQuest->n00 == 4 && pQuest->n13 == 6 && !sub_00000001409A5180(pArg3, pQuest->eFilter, 13))
    {
        *pArg2 = 12;
        return;
    }
    *pArg2 = pQuest->n13;
}
