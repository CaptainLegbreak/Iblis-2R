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

// A counted reference: copying adds one, destruction drops one and frees the object with the last.
struct Ref_140801690
{
    Shared_140801690* pShared;

    Ref_140801690(const Ref_140801690& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~Ref_140801690()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

struct RefArray_140801690
{
    Ref_140801690* pData;       // 0x00
    unsigned int nLength;       // 0x08
    unsigned int nReserved;     // 0x0C

    bool Exists(Shared_140801690* p) const
    {
        unsigned int j = 0;
        for (; j < nLength; ++j)
        {
            if (p == pData[j].pShared)
                break;
        }
        return j != nLength;
    }
};

bool sub_00000001407FC2B0(RefArray_140801690* pArray, unsigned int nNewCapacity);   // 0x00000001407FC2B0

struct Owner_140801690
{
    char pad00[0x18];
    Ref_140801690* pSource;     // 0x18
    unsigned int nSource;       // 0x20
    char pad24[4];
    RefArray_140801690 tUnique; // 0x28
};

// Rebuilds the unique list: drops every reference it holds, then adds each source entry that is not in it yet.
// 0x0000000140801690
void sub_0000000140801690(Owner_140801690* pOwner)
{
    RefArray_140801690& tUnique = pOwner->tUnique;
    Ref_140801690* pEnd = tUnique.pData + tUnique.nLength;
    for (int i = -(int)tUnique.nLength; i < 0; ++i)
    {
        Shared_140801690* p = pEnd[i].pShared;
        if (p)
            p->Release();
    }
    tUnique.nLength = 0;

    for (unsigned int i = 0; i < pOwner->nSource; ++i)
    {
        Shared_140801690* p = pOwner->pSource[i].pShared;
        if (tUnique.Exists(p))
            continue;
        unsigned int nLength = tUnique.nLength;
        if (nLength < tUnique.nReserved || sub_00000001407FC2B0(&tUnique, nLength + 1))
        {
            Ref_140801690* pSlot = &tUnique.pData[nLength];
            tUnique.nLength = nLength + 1;
            if (pSlot)
            {
                pSlot->pShared = p;
                if (p)
                    _InterlockedIncrement(&p->nRefs);
            }
        }
    }
}
