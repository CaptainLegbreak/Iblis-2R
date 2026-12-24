struct Place_14078DD70 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_14078DD70) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_14078DD70) noexcept {}
extern "C" long _InterlockedIncrement(long volatile* p);
extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Shared_14078DD70
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Ref_14078DD70
{
    Shared_14078DD70* p;
    Ref_14078DD70(Shared_14078DD70* pShared) : p(pShared) { if (p) _InterlockedIncrement(&p->nRefs); }
    Ref_14078DD70(const Ref_14078DD70& o) : p(o.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~Ref_14078DD70()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Array_14078DD70
{
    Ref_14078DD70* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};
struct Array_140775090;
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCapacity);   // 0x0000000140775090

inline int Add_14078DD70(Array_14078DD70* pArray, const Ref_14078DD70& tValue)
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
                return g_0000000141C48F60;
        }
        if (!sub_0000000140775090((Array_140775090*)pArray, nCapacity))
            return g_0000000141C48F60;
    }
    Ref_14078DD70* pData = pArray->pData;
    pArray->nCount = nNewCount;
    new (&pData[nCount], Place_14078DD70()) Ref_14078DD70(tValue);
    return nCount;
}

struct Owner_14078DD70
{
    char pad00[0x18];
    Array_14078DD70 tItems;                 // 0x18
};

Shared_14078DD70* sub_0000000140796EF0(void* pMemory, Owner_14078DD70* pOwner, unsigned int nIndex, int nKind, void* pData);   // 0x0000000140796EF0

// 0x000000014078DD70
Shared_14078DD70* sub_000000014078DD70(Owner_14078DD70* pOwner, int nKind, void* pData)
{
    Shared_14078DD70* pResult = 0;
    unsigned int nIndex = pOwner->tItems.nCount;
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0x88, 8, 0) : sub_0000000140771E50(0x88, 8, 0);
    Ref_14078DD70 tItem(pMemory ? sub_0000000140796EF0(pMemory, pOwner, nIndex, nKind, pData) : pResult);
    if (!tItem.p || Add_14078DD70(&pOwner->tItems, tItem) == g_0000000141C48F60)
        return pResult;
    return tItem.p;
}
