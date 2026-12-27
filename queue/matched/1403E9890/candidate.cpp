// The Debug build's source for this function (Iblis-2R-Debug 0x140F2BAE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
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
static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0

static __forceinline int sub_00000001419F3510(unsigned char* pArg1, int nArg2)
{
    return At5(pArg1, nArg2 >> 3) & At5(((unsigned int*)g_dwBitMasks), nArg2 & 7);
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
namespace dbg_1419F34C0 {
static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0

static __forceinline void sub_00000001419F34C0(unsigned char* pArg1, int nArg2)
{
    At5(pArg1, nArg2 >> 3) |= At5(((unsigned int*)g_dwBitMasks), nArg2 & 7);
}

}
namespace dbg_1409A5220 {
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001409A5630(int a0, int a1) { return dbg_1409A5630::sub_00000001409A5630(a0, a1); }
static __forceinline void sub_00000001419F34C0(void* a0, int a1) { dbg_1419F34C0::sub_00000001419F34C0((unsigned char*)a0, a1); }

static __forceinline void sub_00000001409A5220(void** hQuestRecord, int nArg2, int nArg3)
{
    D2_ASSERT(hQuestRecord != nullptr);
    void** pLocal1 = hQuestRecord;
    int nLocal2 = sub_00000001409A5630(nArg2, nArg3);
    void* pLocal3 = *pLocal1;
    sub_00000001419F34C0(pLocal3, nLocal2);
}
#undef BC_ASSERT
}
namespace dbg_140D9F660 {
#define BC_ASSERT(...) ((void)0)
struct D2QuestDataStrc
{
    int nId;                                 // +0x000
    char _unk0x004[0x30C];
    D2QuestDataStrc* pNext;                  // +0x310
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pFirst;                 // +0x00
};

struct D2GameStrc
{
    char _unk0x0000[0x21D8];
    D2QuestInfoStrc* pQuestInfo;             // +0x21D8
};

static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* ptGame, int nId)
{
    D2QuestInfoStrc* ptInfo = ptGame->pQuestInfo;
    if (nId < 0)
    {
        BC_ASSERT(nId >= 0);
        return 0;
    }
    if (!ptInfo)
        return 0;
    D2QuestDataStrc* ptQuest = ptInfo->pFirst;
    while (ptQuest)
    {
        if (ptQuest->nId == nId)
            return ptQuest;
        ptQuest = ptQuest->pNext;
    }
    return 0;
}
#undef BC_ASSERT
}
struct D2GameStrc;
struct D2QuestDataStrc;
struct D2QuestDataStrc
{
    char _unk0x00[0x14];
    unsigned char fState;                   // 0x14
    char _unk0x15[0x27];
    unsigned char n3C;                      // 0x3C
};

static __forceinline int sub_00000001409A5180(void* a0, int a1, int a2) { return dbg_1409A5180::sub_00000001409A5180((void**)a0, a1, a2); }
static __forceinline void sub_00000001409A5220(void* a0, int a1, int a2) { dbg_1409A5220::sub_00000001409A5220((void**)a0, a1, a2); }
struct Owner_1402C4E80;
struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80*, Unit_1402C4E80*);   // 0x00000001402C4E80
static __forceinline void* Call_sub_00000001402C4E80(void* a0, void* a1) { return (void*)sub_00000001402C4E80((Owner_1402C4E80*)a0, (Unit_1402C4E80*)a1); }
static __forceinline D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* a0, int a1) { return (D2QuestDataStrc*)dbg_140D9F660::QUESTS_GetQuestData((dbg_140D9F660::D2GameStrc*)a0, a1); }

// 0x00000001403E9890
int sub_00000001403E9890(D2GameStrc* pArg1, void* pArg2, void* pArg3)
{
    void* pLocal1 = Call_sub_00000001402C4E80(pArg1, pArg2);
    if (sub_00000001409A5180(pLocal1, 27, 0) == 1 || sub_00000001409A5180(pLocal1, 27, 1) == 1)
        return 0;
    D2QuestDataStrc* pLocal2 = QUESTS_GetQuestData(pArg1, 24);
    if (pLocal2)
    {
        if (pLocal2->fState == 2)
        {
            if (pLocal2->n3C == 1)
                sub_00000001409A5220(pLocal1, 27, 5);
            else
                sub_00000001409A5220(pLocal1, 27, 2);
        }
        else if (pLocal2->fState == 3)
            sub_00000001409A5220(pLocal1, 27, 3);
    }
    return 0;
}
