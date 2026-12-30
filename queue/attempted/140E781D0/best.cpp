// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Place_140E781D0 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140E781D0) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140E781D0) noexcept {}

struct Resource_140E781D0
{
    char a00[0x88];
    long nReferences;                       // 0x88
    long nPending;                          // 0x8C
};
struct Id_140E781D0
{
    unsigned int nValue;

    Id_140E781D0(const Id_140E781D0& o) : nValue(o.nValue) {} explicit Id_140E781D0(unsigned int n) : nValue(n) {} 
};
struct Span_140E781D0
{
    const Id_140E781D0* pData;              // 0x00
    unsigned int nCount;                    // 0x08
};
struct Slot_140E781D0
{
    Resource_140E781D0** pp;

    explicit Slot_140E781D0(Resource_140E781D0** q) : pp(q) {}
    ~Slot_140E781D0() {} 
    Resource_140E781D0* operator->() const { return *pp; }
};
struct Pool_140E781D0
{
    char a000[0x1D8];
    Resource_140E781D0*** pPages;           // 0x1D8

    Resource_140E781D0*& Get(Id_140E781D0 t) const { return pPages[(unsigned long long)t.nValue >> 9][t.nValue & 0x1FF]; }
    Slot_140E781D0 Slot(const Id_140E781D0& t) const { return Slot_140E781D0(&Get(t)); }
    static bool Release(Resource_140E781D0*& p, unsigned int n)
    {
        const long nDrop = -(long)n;
        _InterlockedExchangeAdd(&p->nPending, nDrop);
        return _InterlockedExchangeAdd(&p->nReferences, nDrop) == n;
    }
    bool ReleaseId(const Id_140E781D0& t, const unsigned int& n) { return Release(Get(t), n); }
    struct Lambda { Pool_140E781D0* pThis; const Id_140E781D0& t; const unsigned int& n; bool operator()() const { return Release(pThis->Get(t), n); } };
    void sub_0000000140E77BC0(const Span_140E781D0& tIds);   // 0x0000000140E77BC0
    void sub_0000000140E781D0(const Span_140E781D0& tIds);   // 0x0000000140E781D0
};
// An array of at most N elements inside itself.
template <class T, unsigned int N> struct FixedArray_140E781D0
{
    unsigned int nCount;                    // 0x00
    unsigned char aInline[N * sizeof(T) + 3];   // 0x04

    __forceinline FixedArray_140E781D0() : nCount(0) {}
    __forceinline T* Elements() { return (T*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline unsigned int Count() const { return nCount; }
    __forceinline T& operator[](unsigned int i) { return Elements()[i]; }
    __forceinline unsigned int Add(const T& tNew)
    {
        const unsigned int nOld = nCount;
        nCount = nOld + 1;
        new (Elements() + nOld, Place_140E781D0()) T(tNew);
        return nOld;
    }
    __forceinline Span_140E781D0 View() { Span_140E781D0 t; t.pData = Elements(); t.nCount = nCount; return t; }
};

// Drops one reference for every number in the list; runs of one number are dropped at once. Those that lost their
// last reference are freed sixteen at a time.
// 0x0000000140E781D0
void Pool_140E781D0::sub_0000000140E781D0(const Span_140E781D0& tIds)
{
    const unsigned int nCount = tIds.nCount;
    FixedArray_140E781D0<Id_140E781D0, 16> tFree;
    for (unsigned int i = 0; i < nCount;)
    {
        const Id_140E781D0 tId = tIds.pData[i];
        unsigned int nNext = i + 1;
        while (nNext < nCount && tIds.pData[nNext].nValue == tId.nValue)
            ++nNext;
        const unsigned int nRun = nNext - i;
        if ((int)tId.nValue >= 0 && Get(tId))
        {
            const Lambda tDrop = { this, tId, nRun };
            if (tDrop())
            {
                 tFree.Add(tId);
                if (tFree.Count() == 16)
                {
                    sub_0000000140E77BC0(tFree.View());
                    tFree.nCount = 0;
                }
            }
        }
        i = nNext;
    }
    if (tFree.Count())
        sub_0000000140E77BC0(tFree.View());
}
