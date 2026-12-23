extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_1407EB220
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// A reference to a shared object; moved between slots as raw bytes.
struct Ref_1407EB220
{
    Shared_1407EB220* pShared;

    void Release()
    {
        Shared_1407EB220* p = pShared;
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

struct RefArray_1407EB220
{
    Ref_1407EB220* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
};

// Releases the references in [pFirst, pLast), last first.
inline void Destroy_1407EB220(Ref_1407EB220* pFirst, Ref_1407EB220* pLast)
{
    (void)pFirst;
    pLast[-1].Release();
}

inline void Relocate_1407EB220(Ref_1407EB220* pDst, const Ref_1407EB220* pSrc)
{
    unsigned char* pTo = reinterpret_cast<unsigned char*>(pDst);
    const unsigned char* pFrom = reinterpret_cast<const unsigned char*>(pSrc);
    for (unsigned int i = 0; i < sizeof(Ref_1407EB220); ++i)
        pTo[i] = pFrom[i];
}

inline void RemoveSwap_1407EB220(RefArray_1407EB220* pArray, const unsigned int& nIndex)
{
    unsigned int nLast = pArray->nCount - 1;
    Destroy_1407EB220(&pArray->pData[nIndex], &pArray->pData[nIndex + 1]);
    pArray->nCount = nLast;
    if (nIndex != nLast)
        Relocate_1407EB220(&pArray->pData[nIndex], &pArray->pData[nLast]);
}

// Removes the reference at nIndex without keeping the order: releases it and moves the last one into its slot.
// 0x00000001407EB220
void sub_00000001407EB220(RefArray_1407EB220* pArray, unsigned int nIndex)
{
    RemoveSwap_1407EB220(pArray, nIndex);
}
