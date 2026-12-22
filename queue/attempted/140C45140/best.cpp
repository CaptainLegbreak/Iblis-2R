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
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// The last user of some shared records lets go of them: for each key the record's use count goes down, and a record nobody
// uses any more is stamped with the time and taken out of the store's lists. All under the store's writer lock.
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
extern "C" __declspec(dllimport) unsigned long WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    struct W_nCounter_0 { unsigned long long v; }; W_nCounter_0 w_nCounter; w_nCounter.v = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = w_nCounter.v / nFrequency;
    const unsigned long long nPart = w_nCounter.v % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

struct Array_140C51170;
struct Store_140C45140;
extern void* g_000000014178FD48[];   // 0x000000014178FD48
void sub_0000000140C4A160();   // 0x0000000140C4A160

struct Bound_140C45140
{
    char aPlaceholders[8];                  // 0x00
    Store_140C45140* pStore;                // 0x08
    Bound_140C45140() {}
    Bound_140C45140(Store_140C45140* p) : pStore(p) {}
};
struct Bind_140C45140
{
    void (*pfnCompare)();                   // 0x00
    Bound_140C45140 tBound;                 // 0x08
    __forceinline Bind_140C45140(const Bind_140C45140& t) : pfnCompare(t.pfnCompare), tBound(t.tBound) {}
    __forceinline Bind_140C45140(void (*pfn)(), Store_140C45140* p) : pfnCompare(pfn), tBound(p) {}
};
struct Callable_140C45140
{
    const void* pVtbl;                      // 0x00
    Bind_140C45140 tBind;                   // 0x08
    __forceinline Callable_140C45140(const Bind_140C45140& t) : tBind(t) { pVtbl = g_000000014178FD48; }
};
inline void* operator new(unsigned long long, void* p) { return p; }
struct Comparator_140C51170
{
    unsigned long long nTag;                // 0x00
    char inlineStorage[32];                 // 0x08
    __forceinline Comparator_140C51170(const Bind_140C45140& t) { new ((void*)this) Callable_140C45140(t); }
    ~Comparator_140C51170();
    Comparator_140C51170(const Comparator_140C51170&);
};
bool sub_0000000140C51170(Array_140C51170* a, void* key, unsigned long long& outputIndex, void*& output, Comparator_140C51170 compare);   // 0x0000000140C51170

struct Object_140C50620;
struct Object_140C506E0;
struct Object_140C507A0;
struct Object_140C50AD0;
void sub_0000000140C50620(Object_140C50620* pThis, unsigned long long nId, bool bAdd);   // 0x0000000140C50620
void sub_0000000140C506E0(Object_140C506E0* pThis, unsigned long long nId, bool bAdd);   // 0x0000000140C506E0
void sub_0000000140C507A0(Object_140C507A0* pThis, unsigned long long nId, bool bAdd);   // 0x0000000140C507A0
void sub_0000000140C50AD0(Object_140C50AD0* pThis, unsigned long long nId, bool bAdd);   // 0x0000000140C50AD0

struct OptionalId_140C45140
{
    unsigned long long nValue;              // 0x00
    bool bHasValue;                         // 0x08
};
struct Entry_140C45140
{
    char unk0x00[0x10];
    unsigned int nUses;                     // 0x10
    bool bInUse;                            // 0x14
    char unk0x15[0x0B];
    unsigned long long nReleased;           // 0x20
    char unk0x28[0x38];
    OptionalId_140C45140 tFirst;            // 0x60
    OptionalId_140C45140 tSecond;           // 0x70
    OptionalId_140C45140 tThird;            // 0x80
    bool bUsed;                             // 0x90
    char unk0x91[0x07];
};

struct Key_140C45140
{
    virtual void Destroy(int nFlags);
    char unk0x08[0x20];
};

struct Store_140C45140
{
    char unk0x000[0x10];
    void* hWriter;                          // 0x000010
    char unk0x018[0x1E188 - 0x18];
    Entry_140C45140* pEntries;              // 0x01E188
    char unk0x1E190[0x75878 - 0x1E190];
    char aFirst[0xC3AA8 - 0x75878];         // 0x075878
    char aThird[0xD3B18 - 0xC3AA8];         // 0x0C3AA8
    char aSecond[0x503940 - 0xD3B18];       // 0x0D3B18
    char tByKey[0x10];                      // 0x503940

    __forceinline bool Find(void* pKey, unsigned long long& nEntry)
    {
        unsigned long long nWhere;
        return sub_0000000140C51170((Array_140C51170*)tByKey, pKey, nWhere, (void*&)nEntry, Hold1(Bind_140C45140(&sub_0000000140C4A160, this)));
    }
    __forceinline void Remove(unsigned long long nEntry)
    {
        Entry_140C45140& tEntry = pEntries[nEntry];
        if (tEntry.bUsed)
        {
            if (tEntry.tSecond.bHasValue)
                sub_0000000140C50AD0((Object_140C50AD0*)aSecond, tEntry.tSecond.nValue, true);
            if (tEntry.tFirst.bHasValue)
                sub_0000000140C506E0((Object_140C506E0*)aFirst, tEntry.tFirst.nValue, true);
            if (tEntry.tThird.bHasValue)
                sub_0000000140C507A0((Object_140C507A0*)aThird, tEntry.tThird.nValue, true);
        }
        sub_0000000140C50620((Object_140C50620*)&pEntries, nEntry, true);
    }
};

struct WriterLock_140C45140
{
    Store_140C45140* pStore;
    __forceinline WriterLock_140C45140(Store_140C45140* p) : pStore(p) { WaitForSingleObject(pStore->hWriter, 0xFFFFFFFF); }
    __forceinline ~WriterLock_140C45140() { ReleaseSemaphore(pStore->hWriter, 1, nullptr); }
};

inline void DestroyRange(Key_140C45140* pFirst, Key_140C45140* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->Destroy(0);
}

struct Uses_140C45140
{
    Store_140C45140* pStore;                // 0x00
    Key_140C45140* pKeys;                   // 0x08
    unsigned long long nKeys;               // 0x10
    unsigned long long nCapacity;           // 0x18
    bool bReleased;                         // 0x20

    void sub_0000000140C45140();
};

// 0x0000000140C45140
void Uses_140C45140::sub_0000000140C45140()
{
    Store_140C45140* const pLocked = pStore;
    bReleased = true;
    WaitForSingleObject(pLocked->hWriter, 0xFFFFFFFF);
    for (Key_140C45140 *pKey = pKeys, *pEnd = pKeys + nKeys; pKey != pEnd; ++pKey)
    {
        unsigned long long nFound;
        if (pStore->Find(pKey, nFound))
        {
            struct W_nEntry_4 { unsigned long long v; }; W_nEntry_4 w_nEntry; w_nEntry.v = nFound;
            Entry_140C45140& tEntry = AtA(pStore->pEntries, w_nEntry.v);
            if (tEntry.bUsed && tEntry.nUses > 0)
            {
                tEntry.nReleased = TIME_GetNanoseconds(); _ReadWriteBarrier();
                if (--tEntry.nUses == 0)
                {
                    tEntry.bInUse = false;
                    pStore->Remove(w_nEntry.v);
                }
            }
        }
    }
    DestroyRange(pKeys, pKeys + nKeys);
    nKeys = 0;
    ReleaseSemaphore(pLocked->hWriter, 1, nullptr);
}
