#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Shared_140790570
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08

    // Drops one reference; the last one destroys the object and frees it.
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};

// A counted reference: copying adds one.
struct Ref_140790570
{
    Shared_140790570* pShared;

    Ref_140790570(const Ref_140790570& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

// A position in the array; a struct so that the compiler gives it a stack slot.
struct Index_140790570
{
    unsigned int n;
};
struct RefArray_140790570
{
    Ref_140790570* pData;       // 0x00
    unsigned int nLength;       // 0x08
    unsigned int nReserved;     // 0x0C

    void RemoveAll()
    {
        const unsigned int nCount = nLength;
        Ref_140790570* pEnd = pData + nCount;
        for (int i = -(int)nCount; i < 0; ++i)
        {
            Shared_140790570* p = pEnd[i].pShared;
            if (p)
                p->Release();
        }
        nLength = 0;
    }
    Ref_140790570* AddLast();
};
bool sub_000000014078B190(RefArray_140790570* pArray, unsigned int nNewCapacity);   // 0x000000014078B190
// iblis: differs this unit's own view of the array, typed by its counted references; same layout
inline Ref_140790570* RefArray_140790570::AddLast()
{
    Index_140790570 tIndex;
    tIndex.n = nLength;
    const unsigned int& nIndex = tIndex.n;
    if (nIndex < nReserved || sub_000000014078B190(this, nIndex + 1))
    {
        nLength = nIndex + 1;
        return &pData[nIndex];
    }
    return nullptr;
}
struct Owner_140790570
{
    char pad00[0x18];
    Ref_140790570* pSource;     // 0x18
    unsigned int nSource;       // 0x20
    char pad24[4];
    RefArray_140790570 tUnique; // 0x28
};

inline bool Exists_140790570(const Ref_140790570* pData, unsigned int nLength, Shared_140790570* p)
{
    for (unsigned int i = 0; i < nLength; ++i)
    {
        if (p == pData[i].pShared)
            return true;
    }
    return false;
}
// Rebuilds the unique list: drops every reference it holds, then adds each source entry that is not in it yet.
// 0x0000000140790570
void sub_0000000140790570(Owner_140790570* pOwner)
{
    pOwner->tUnique.RemoveAll();

    for (unsigned int i = 0; i < pOwner->nSource; ++i)
    {
        Shared_140790570* p = pOwner->pSource[i].pShared;
        if (!Exists_140790570(pOwner->tUnique.pData, pOwner->tUnique.nLength, p))
        {
            Ref_140790570* pSlot = pOwner->tUnique.AddLast();
            if (pSlot)
            {
                pSlot->pShared = p;
                if (p)
                    _InterlockedIncrement(&p->nRefs);
            }
        }
    }
}
