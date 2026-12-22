#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Shared_140801690
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08

    // Drops one reference; the last one destroys the object and frees it.
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};

// A counted reference: copying adds one.
struct Ref_140801690
{
    Shared_140801690* pShared;

    Ref_140801690(const Ref_140801690& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

// A position in the array; a struct so that the compiler gives it a stack slot.
struct Index_140801690
{
    unsigned int n;
};
struct RefArray_140801690
{
    Ref_140801690* pData;       // 0x00
    unsigned int nLength;       // 0x08
    unsigned int nReserved;     // 0x0C

    void RemoveAll()
    {
        const unsigned int nCount = nLength;
        Ref_140801690* pEnd = pData + nCount;
        for (int i = -(int)nCount; i < 0; ++i)
        {
            Shared_140801690* p = pEnd[i].pShared;
            if (p)
                p->Release();
        }
        nLength = 0;
    }
    Ref_140801690* AddLast();
};
bool sub_00000001407FC2B0(RefArray_140801690* pArray, unsigned int nNewCapacity);   // 0x00000001407FC2B0
// iblis: differs this unit's own view of the array, typed by its counted references; same layout
inline Ref_140801690* RefArray_140801690::AddLast()
{
    Index_140801690 tIndex;
    tIndex.n = nLength;
    const unsigned int& nIndex = tIndex.n;
    if (nIndex < nReserved || sub_00000001407FC2B0(this, nIndex + 1))
    {
        nLength = nIndex + 1;
        return &pData[nIndex];
    }
    return nullptr;
}
struct Owner_140801690
{
    char pad00[0x18];
    Ref_140801690* pSource;     // 0x18
    unsigned int nSource;       // 0x20
    char pad24[4];
    RefArray_140801690 tUnique; // 0x28
};

inline bool Exists_140801690(const Ref_140801690* pData, unsigned int nLength, Shared_140801690* p)
{
    for (unsigned int i = 0; i < nLength; ++i)
    {
        if (p == pData[i].pShared)
            return true;
    }
    return false;
}
// Rebuilds the unique list: drops every reference it holds, then adds each source entry that is not in it yet.
// 0x0000000140801690
void sub_0000000140801690(Owner_140801690* pOwner)
{
    pOwner->tUnique.RemoveAll();

    for (unsigned int i = 0; i < pOwner->nSource; ++i)
    {
        Shared_140801690* p = pOwner->pSource[i].pShared;
        if (!Exists_140801690(pOwner->tUnique.pData, pOwner->tUnique.nLength, p))
        {
            Ref_140801690* pSlot = pOwner->tUnique.AddLast();
            if (pSlot)
            {
                pSlot->pShared = p;
                if (p)
                    _InterlockedIncrement(&p->nRefs);
            }
        }
    }
}
