#include <intrin.h>
// Adds to a stat of a list, drops the entry when it ends at zero, and tells the list's owner through its callback.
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
extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

// The bodies verified for 0x0000000140078480 and 0x0000000140078490, here because the caller was compiled
// knowing which registers they leave alone (LTCG).
// 0x0000000140078480
static __declspec(noinline) void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}

// 0x0000000140078490
static __declspec(noinline) void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}

struct Guard_140138250
{
    unsigned char pad00[0x11];
    unsigned char nExpected;                // 0x11
};

static const unsigned char g_0000000141717CE8[16] = { 0x0F, 0x05, 0x03, 0x07, 0x0A, 0x01, 0x06, 0x0B, 0x04, 0x02, 0x0E, 0x0C, 0x00, 0x0D, 0x09, 0x08 };
extern Guard_140138250* g_0000000141D68208;   // 0x0000000141D68208

typedef void (*StatCallback_140250F90)(void* pGame, void* pOwner, void* pUnit, int nStat, int nOld, int nNew);
struct Module_140250F90
{
    unsigned long long nBase;               // 0x00
    unsigned long long nSize;               // 0x08
};
extern Module_140250F90* g_0000000141D68230;   // 0x0000000141D68230
static const unsigned char g_0000000141717CC8[16] = { 0x0C, 0x05, 0x09, 0x02, 0x08, 0x01, 0x06, 0x03, 0x0F, 0x0E, 0x04, 0x07, 0x0B, 0x0D, 0x0A, 0x00 };
__forceinline unsigned char Decode_140138250(unsigned char n)
{
    unsigned char d = (unsigned char)((g_0000000141717CE8[n >> 4] << 4) | g_0000000141717CE8[n & 0xF]);
    d ^= 0xCE;
    return _rotl8((unsigned char)(_rotr8(d, 3) ^ 0xC7), 3);
}

__forceinline unsigned char Encode(unsigned char n)
{
    const unsigned long long d = _rotl8((unsigned char)(_rotr8(n, 3) ^ 0xC7), 3) ^ 0xCEull;
    return (unsigned char)((g_0000000141717CC8[d >> 4] << 4) | g_0000000141717CC8[d & 0xF]);
}
__forceinline bool IsInModule(StatCallback_140250F90 pfn)
{
    return (unsigned long long)pfn < g_0000000141D68230->nBase + g_0000000141D68230->nSize && (unsigned long long)pfn >= g_0000000141D68230->nBase;
}

struct Entry_140250C10
{
    int nKey;                               // 0x00
    int nValue;                             // 0x04
};
struct Table_140250C10
{
    Entry_140250C10* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};
struct Entry;
struct Array;
Entry_140250C10* sub_0000000140250C10(Table_140250C10* table, int key);   // 0x0000000140250C10
Entry* sub_0000000140250C90(Array* array, int key);   // 0x0000000140250C90
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

static __forceinline void MoveCount(Entry_140250C10* pTo, const Entry_140250C10* pFrom, unsigned long long nCount) { memcpy(pTo, pFrom, nCount * sizeof(Entry_140250C10)); }
static __forceinline void Move(Entry_140250C10* pTo, const Entry_140250C10* pFirst, const Entry_140250C10* pLast) { const unsigned long long n = pLast - pFirst; _ReadWriteBarrier(); MoveCount(pTo, pFirst, n); }
struct StatRecord_140250F90
{
    char unk0x00[5];
    unsigned char nFlags5;                  // 0x05
    char unk0x06[0x46];
    bool b4C;                               // 0x4C
    char unk0x4D[2];
    bool b4F;                               // 0x4F
};
struct StatList_140250F90
{
    char unk0x000[0x1C];
    unsigned int dwFlags;                   // 0x01C
    char unk0x020[0xC0];
    void* pOwner;                           // 0x0E0
    Table_140250C10 tStats;                 // 0x0E8
    char unk0x0F8[0xAB8];
    StatCallback_140250F90 pfnCallback;     // 0xBB0
    void* pGame;                            // 0xBB8
};

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
__forceinline void CheckCallback(StatCallback_140250F90 pfn, unsigned char& nGuard)
{
    if (!g_0000000141D68230)
        *(volatile unsigned char*)&nGuard = 0xEF;   // 0x68 encoded
    else
        nGuard = Encode(IsInModule(pfn) ? 0x69 : 0x68);
    sub_0000000140078480(&nGuard);
    unsigned char n = nGuard;
    unsigned char& q = n;
    q += 4;
    _ReadWriteBarrier();
    q -= 4;
    nGuard = n;
    sub_0000000140078490(&nGuard);
    if (Decode_140138250(nGuard) == g_0000000141D68208->nExpected)
    {
        pfn = nullptr;
        const unsigned int n = *(volatile unsigned char*)pfn;
    }
}

// 0x0000000140250F90
int sub_0000000140250F90(StatList_140250F90* pList, int nStat, int nAdd, const StatRecord_140250F90* pRecord, void* pUnit)
{
    Table_140250C10& tStats = pList->tStats;
    Entry_140250C10* pEntry = sub_0000000140250C10(&tStats, nStat);
    if (!pEntry)
        pEntry = (Entry_140250C10*)sub_0000000140250C90((Array*)&tStats, nStat);
    const int nOld = pEntry->nValue;
    const int nNew = nAdd + nOld;
    pEntry->nValue = nNew;
    if (pEntry->nValue > 0 && pRecord->b4F)
        pList->dwFlags |= 0x20000000;
    if (pEntry->nValue == 0 && !pRecord->b4C)
    {
        Entry_140250C10* const pAt = tStats.pEntries + (pEntry - tStats.pEntries);
        Move(pAt, pAt + 1, (&AtB(tStats.pEntries, tStats.nCount)));
        --tStats.nCount;
    }
    StatCallback_140250F90& pfnCheck = *(StatCallback_140250F90*)&nAdd; pfnCheck = pList->pfnCallback;
    if (pfnCheck && (pRecord->nFlags5 & 4))
    {
        unsigned char nGuard;
        CheckCallback(pfnCheck, nGuard);
        pfnCheck = *(const volatile StatCallback_140250F90*)&pList->pfnCallback; _ReadWriteBarrier();
        pfnCheck(pList->pGame, pList->pOwner, pUnit, nStat, nOld, nNew);
    }
    return nNew;
}
