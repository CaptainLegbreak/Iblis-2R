#include <intrin.h>

struct Tag_140EFF1B0 {};
inline void* operator new(unsigned long long, void* pWhere, Tag_140EFF1B0) { return pWhere; }
inline void operator delete(void*, void*, Tag_140EFF1B0) {}

struct Shared_140EFF1B0
{
    virtual void Unused();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};

struct Ref_140EFF1B0
{
    Shared_140EFF1B0* p;
    Ref_140EFF1B0() : p(nullptr) {}
    ~Ref_140EFF1B0()
    {
        Shared_140EFF1B0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            pShared->Destroy();
    }
};

struct Array_1407E61B0
{
    Ref_140EFF1B0* pData;                   // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

// Resizes the array of shared references to nSize: releases the references past the new size, or grows the
// storage (by half plus eight) and clears the new references. Fails when the storage cannot grow.
// 0x0000000140EFF1B0
bool sub_0000000140EFF1B0(Array_1407E61B0* pArray, unsigned int nSize)
{
    unsigned int nOldSize = pArray->nSize;
    if (nSize < nOldSize)
    {
        Ref_140EFF1B0* pEnd = &pArray->pData[nOldSize];
        for (long long i = (int)(nSize - nOldSize); i < 0; ++i)
            pEnd[i].~Ref_140EFF1B0();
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
        if (!sub_00000001407E61B0(pArray, nCount))
            return false;
    construct:
        Ref_140EFF1B0* pEnd = &pArray->pData[nSize];
        for (long long i = (int)(nOldSize - nSize); i < 0; ++i)
            new (&pEnd[i], Tag_140EFF1B0()) Ref_140EFF1B0;
    }
    pArray->nSize = nSize;
    return true;
}
