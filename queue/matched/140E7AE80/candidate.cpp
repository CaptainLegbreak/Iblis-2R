#include <intrin.h>

struct Tag_140E7AE80 {};
inline void* operator new(unsigned long long, void* pWhere, Tag_140E7AE80) { return pWhere; }
inline void operator delete(void*, void*, Tag_140E7AE80) {}

struct Shared_140E7AE80
{
    virtual void Unused();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};

struct Ref_140E7AE80
{
    Shared_140E7AE80* p;
    Ref_140E7AE80() : p(nullptr) {}
    ~Ref_140E7AE80()
    {
        Shared_140E7AE80* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Destroy();
    }
};

struct Array_140775090
{
    Ref_140E7AE80* pData;                   // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

// Resizes the array of shared references to nSize: releases the references past the new size, or grows the
// storage (by half plus eight) and clears the new references. Fails when the storage cannot grow.
// 0x0000000140E7AE80
bool sub_0000000140E7AE80(Array_140775090* pArray, unsigned int nSize)
{
    unsigned int nOldSize = pArray->nSize;
    if (nSize < nOldSize)
    {
        Ref_140E7AE80* pEnd = &pArray->pData[nOldSize];
        for (long long i = (int)(nSize - nOldSize); i < 0; ++i)
            pEnd[i].~Ref_140E7AE80();
    }
    else if (nSize > nOldSize)
    {
        unsigned int nCount;
        if (!pArray->nCapacity)
            nCount = nSize;
        else if (nSize > pArray->nCapacity)
        {
            if (!nSize)
                nCount = 8;
            else
            {
                nCount = nSize + 8 + (nSize >> 1);
                if (nCount < nSize)
                    return false;
            }
        }
        else
            goto construct;
        if (!sub_0000000140775090(pArray, nCount))
            return false;
    construct:
        Ref_140E7AE80* pEnd = &pArray->pData[nSize];
        for (long long i = (int)(nOldSize - nSize); i < 0; ++i)
            new (&pEnd[i], Tag_140E7AE80()) Ref_140E7AE80;
    }
    pArray->nSize = nSize;
    return true;
}
