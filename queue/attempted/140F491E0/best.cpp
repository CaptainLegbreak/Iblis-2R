// iblis: std:c++17
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Makes a shared resource out of a description: allocates and constructs it, then copies the description's name, size and
// entries. Gives an empty reference without a device or memory.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
#include <new>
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
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(_RTL_CRITICAL_SECTION* pSection, unsigned long nSpinCount);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
extern void* g_00000001417B00B0[];   // 0x00000001417B00B0
extern int g_0000000141E2A0CC;   // 0x0000000141E2A0CC

struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    __forceinline SharedRef_0000000140614050() : pShared(nullptr) {}
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Entry_140F491E0
{
    int a[3];
};
struct TripleArray_1407EA320;
bool sub_00000001407EA320(TripleArray_1407EA320* pArray, unsigned int nCount);   // 0x00000001407EA320

// A growable array of 12-byte entries.
struct Entries_140F491E0
{
    Entry_140F491E0* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline Entries_140F491E0() : pData(nullptr), nCount(0), nCapacity(0) {}
    __forceinline void operator=(const Entries_140F491E0& tOther)
    {
        if (&tOther != this)
        { _ReadWriteBarrier();
            struct W_pSource_0 { const Entry_140F491E0* v; }; W_pSource_0 w_pSource; w_pSource.v = tOther.pData; const Entry_140F491E0*& pSource = w_pSource.v;
            Entry_140F491E0* pDest = pData;
            unsigned int o_nOther = tOther.nCount;
            unsigned int& nOther = o_nOther;
            if (pSource != pDest)
            {
                nCount = 0;
                if (pSource && nOther)
                {
                    if (nOther > nCapacity)
                    {
                        if (!sub_00000001407EA320((TripleArray_1407EA320*)this, nOther))
                            return;
                        pDest = pData;
                    }
                    nCount = nOther;
                    for (unsigned int i = 0; i < nOther; ++i)
                    {
                        Entry_140F491E0* pTo = pDest + i;
                        if (pTo)
                            *pTo = AtC(pSource, i);
                    }
                }
            }
        }
    }
};
struct Desc_140F491E0
{
    int nKind;                              // 0x00
    SharedRef_0000000140614050 tName;       // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    Entries_140F491E0 tEntries;             // 0x20

    __forceinline Desc_140F491E0() : nKind(g_0000000141E2A0CC)
    {
        n10 = 0;
        n14 = 0;
        n18 = 0;
    }
    __forceinline void operator=(const Desc_140F491E0& t)
    {
        nKind = t.nKind;
        sub_000000014061D0E0(&tName, t.tName.pShared);
        n10 = t.n10;
        n14 = t.n14;
        n18 = t.n18; _ReadWriteBarrier();
        tEntries = t.tEntries;
    }
};
struct Lock_140F491E0
{
    void* a[5];

    __forceinline Lock_140F491E0() { InitializeCriticalSectionAndSpinCount((_RTL_CRITICAL_SECTION*)this, 0x20); }
};
struct Counted_140F491E0
{
    void** pVtbl;                           // 0x00
    long volatile nRefs;                    // 0x08
    long volatile nWeakRefs;                // 0x0C

    __forceinline Counted_140F491E0()
    {
        nRefs = 0;
        nWeakRefs = 0;
        pVtbl = g_00000001417B00B0;
    }
};
struct Resource_140F491E0 : Counted_140F491E0
{
    Desc_140F491E0 tDesc;                   // 0x10
    int n40;                                // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    bool b58;                               // 0x58
    bool b59;                               // 0x59
    Lock_140F491E0 tLock;                   // 0x60
    Resource_140F491E0* pOwner;             // 0x88
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    volatile int nA0;                               // 0xA0
    volatile int nA4;                               // 0xA4
    void* pA8;                              // 0xA8
    void* pB0;                              // 0xB0
    volatile int nB8;                               // 0xB8
    volatile int nBC;                               // 0xBC

    __forceinline Resource_140F491E0() : n40(0), p48(nullptr), p50(nullptr), b58(false), b59(false),
        pOwner(this), p90(nullptr), p98(nullptr), nA0(0), nA4(0), pA8(nullptr), pB0(nullptr), nB8(0), nBC(0)
    {
    }
};
struct Ref_140F491E0
{
    Resource_140F491E0* p;

    __forceinline Ref_140F491E0(Resource_140F491E0* pNew) : p(pNew)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
};

// 0x0000000140F491E0
Ref_140F491E0* sub_0000000140F491E0(Ref_140F491E0* pResult, void* pDevice, const Desc_140F491E0* pDesc, long long u3_, long long u4_)
{
    if (pDevice)
    {
        void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(sizeof(Resource_140F491E0), 8, 0) : sub_00000001407E2F70(sizeof(Resource_140F491E0), 8, 0);
        if (pMemory)
        {
            Resource_140F491E0* p = (Resource_140F491E0*)pMemory;
            new (p) Resource_140F491E0;
            _InterlockedIncrement(&p->nRefs);
            p->tDesc = *pDesc;
            pResult->p = p;
            return pResult;
        }
    }
    pResult->p = nullptr;
    return pResult;
}
