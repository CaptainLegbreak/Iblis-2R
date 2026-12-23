struct Place_1407FEE90 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_1407FEE90) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_1407FEE90) noexcept {}
extern "C" long _InterlockedIncrement(long volatile* p);
extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Shared_1407FEE90
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Ref_1407FEE90
{
    Shared_1407FEE90* p;
    Ref_1407FEE90(Shared_1407FEE90* pShared) : p(pShared) { if (p) _InterlockedIncrement(&p->nRefs); }
    Ref_1407FEE90(const Ref_1407FEE90& o) : p(o.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~Ref_1407FEE90()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Array_1407FEE90
{
    Ref_1407FEE90* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Array_1407E61B0;
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCapacity);   // 0x00000001407E61B0

inline int Add_1407FEE90(Array_1407FEE90* pArray, const Ref_1407FEE90& tValue)
{
    const unsigned int nCount = pArray->nCount;
    struct NewCount { unsigned int v; } tNewCount;   // read through a reference, as the original's register choice needs
    tNewCount.v = nCount + 1;
    unsigned int& nNewCount = tNewCount.v;
    if (nCount >= pArray->nCapacity)
    {
        unsigned int nCapacity;
        if (!nNewCount)
        {
            nCapacity = nNewCount + 8;
        }
        else
        {
            nCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nCapacity < nNewCount)
                return g_0000000141D38140;
        }
        if (!sub_00000001407E61B0((Array_1407E61B0*)pArray, nCapacity))
            return g_0000000141D38140;
    }
    Ref_1407FEE90* pData = pArray->pData;
    pArray->nCount = nNewCount;
    new (&pData[nCount], Place_1407FEE90()) Ref_1407FEE90(tValue);
    return nCount;
}

struct Owner_1407FEE90
{
    char pad00[0x18];
    Array_1407FEE90 tItems;                 // 0x18
};

Shared_1407FEE90* sub_0000000140808010(void* pMemory, Owner_1407FEE90* pOwner, unsigned int nIndex, int nKind, void* pData);   // 0x0000000140808010

// 0x00000001407FEE90
Shared_1407FEE90* sub_00000001407FEE90(Owner_1407FEE90* pOwner, int nKind, void* pData)
{
    Shared_1407FEE90* pResult = 0;
    unsigned int nIndex = pOwner->tItems.nCount;
    void* pMemory = g_0000000141DE7268 ? g_0000000141DE7268(0x88, 8, 0) : sub_00000001407E2F70(0x88, 8, 0);
    Ref_1407FEE90 tItem(pMemory ? sub_0000000140808010(pMemory, pOwner, nIndex, nKind, pData) : pResult);
    if (!tItem.p || Add_1407FEE90(&pOwner->tItems, tItem) == g_0000000141D38140)
        return pResult;
    return tItem.p;
}
