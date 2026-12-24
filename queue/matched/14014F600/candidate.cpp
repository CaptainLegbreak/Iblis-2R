#include <cstring>

struct Element_1401254E0
{
    unsigned long long a, b;
};

struct Array_1401254E0
{
    Element_1401254E0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001401254E0

    Element_1401254E0* Begin() { return pData; }
    Element_1401254E0* End() { return pData + nCount; }

    void Erase(Element_1401254E0* pFirst, Element_1401254E0* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nBytes = (char*)End() - (char*)pLast;
            memcpy(pFirst, pLast, nBytes & ~15ull);
            nCount = (Element_1401254E0*)((char*)pFirst + (nBytes & ~15ull)) - pData;
        }
    }

    void Resize(unsigned long long nNewCount)
    {
        if (nNewCount < nCount)
            Erase(Begin() + nNewCount, End());
        else if (nNewCount > nCount)
        {
            Reserve(nNewCount);
            for (Element_1401254E0* p = End(), *pLast = Begin() + nNewCount; p != pLast; ++p)
                *p = Element_1401254E0();
            nCount = nNewCount;
        }
    }
};

struct Owner_14014F600
{
    void* p00;
    Array_1401254E0* pArray;                // 0x08

    Element_1401254E0* Resize(const unsigned long long& nCount);
};

// Resizes the owned array of 16-byte entries (new ones zeroed) and returns its data.
// 0x000000014014F600
Element_1401254E0* Owner_14014F600::Resize(const unsigned long long& nCount)
{
    pArray->Resize(nCount);
    return pArray->pData;
}
