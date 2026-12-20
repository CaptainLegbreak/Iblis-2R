#include <intrin.h>
#include <new>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

// A shared reference: adds a reference when copied, drops it (destroying and freeing on the last) when destroyed.
struct SharedRef_1407ED630
{
    Shared_0000000140614050* pShared;

    SharedRef_1407ED630(const SharedRef_1407ED630& tOther) : pShared(tOther.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~SharedRef_1407ED630()
    {
        Shared_0000000140614050* p = pShared;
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

struct Array_1407EA450
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407EA450(Array_1407EA450* pArray, unsigned int nCount);   // 0x00000001407EA450

// A growable array of shared references.
struct RefArray_1407ED630
{
    SharedRef_1407ED630* pData;             // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    void Truncate(unsigned int nCount)
    {
        SharedRef_1407ED630* pEnd = pData + nSize;
        for (int i = (int)(nCount - nSize); i < 0; ++i)
            pEnd[i].~SharedRef_1407ED630();
        nSize = nCount;
    }

    RefArray_1407ED630& operator=(const RefArray_1407ED630& tOther);
};

// Copies the other array's references (sharing them) after dropping this array's own.
// 0x00000001407ED630
RefArray_1407ED630& RefArray_1407ED630::operator=(const RefArray_1407ED630& tOther)
{
    if (&tOther == this)
        return *this;
    unsigned int nCount = tOther.nSize;
    SharedRef_1407ED630* pSource = tOther.pData;
    if (pSource == pData)
        return *this;
    Truncate(0);
    if (!pSource || !nCount)
        return *this;
    if (nCount > nCapacity && !sub_00000001407EA450(reinterpret_cast<Array_1407EA450*>(this), nCount))
        return *this;
    nSize = nCount;
    SharedRef_1407ED630* pDest = pData;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        SharedRef_1407ED630* p = pDest + i;
        if (p)
            new (p) SharedRef_1407ED630(pSource[i]);
    }
    return *this;
}
