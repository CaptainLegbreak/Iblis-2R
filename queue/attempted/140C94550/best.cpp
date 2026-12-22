#include "D2R/Allocator.h"

// A 0x60-byte element with a vtable; every field starts at zero.
struct Element_140C94550
{
    virtual ~Element_140C94550();               // 0x0000000140D74B80
    unsigned long long n08 = 0;                 // 0x08
    unsigned long long n10 = 0;                 // 0x10
    unsigned long long n18 = 0;                 // 0x18
    unsigned long long n20 = 0;                 // 0x20
    unsigned long long n28 = 0;                 // 0x28
    int n30 = 0;                                // 0x30
    unsigned long long n38 = 0;                 // 0x38
    unsigned long long n40 = 0;                 // 0x40
    unsigned long long n48 = 0;                 // 0x48
    unsigned long long n50 = 0;                 // 0x50
    int n58 = 0;                                // 0x58
};

struct Array_140C94550
{
    Element_140C94550* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    void Reserve(unsigned long long nCapacity);   // 0x0000000140C94D00
    void Resize(unsigned long long nNewCount);
};

// Grows the array with zeroed elements or destroys the elements past the new count.
// 0x0000000140C94550
void Array_140C94550::Resize(unsigned long long nNewCount)
{
    if (nNewCount < nCount)
    {
        Element_140C94550* pFirst = pData + nNewCount;
        Element_140C94550* pLast = pData + nCount;
        if (pFirst != pLast)
        {
            for (Element_140C94550* p = pFirst; p != pLast; ++p)
                p->Element_140C94550::~Element_140C94550();
        }
        nCount = pFirst - pData;
        return;
    }
    if (nNewCount > nCount)
        Reserve(nNewCount);
    for (Element_140C94550* p = pData + nCount; p != pData + nNewCount; ++p)
        new (p) Element_140C94550();
    nCount = nNewCount;
}
