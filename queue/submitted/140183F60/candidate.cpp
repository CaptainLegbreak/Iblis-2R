#include <cstring>

struct Element_140150620
{
    unsigned long long a, b;
};

struct Array_140150620
{
    Element_140150620* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000140150620

    Element_140150620* Begin() { return pData; }
    Element_140150620* End() { return pData + nCount; }

    void Erase(Element_140150620* pFirst, Element_140150620* pLast)
    {
        if (pFirst != pLast)
        {
            unsigned long long nBytes = (char*)End() - (char*)pLast;
            memcpy(pFirst, pLast, nBytes & ~15ull);
            nCount = (Element_140150620*)((char*)pFirst + (nBytes & ~15ull)) - pData;
        }
    }

    void Resize(unsigned long long nNewCount)
    {
        if (nNewCount < nCount)
            Erase(Begin() + nNewCount, End());
        else if (nNewCount > nCount)
        {
            Reserve(nNewCount);
            for (Element_140150620* p = End(), *pLast = Begin() + nNewCount; p != pLast; ++p)
                *p = Element_140150620();
            nCount = nNewCount;
        }
    }
};

struct Owner_140183F60
{
    void* p00;
    Array_140150620* pArray;                // 0x08

    Element_140150620* Resize(const unsigned long long& nCount);
};

// Resizes the owned array of 16-byte entries (new ones zeroed) and returns its data.
// 0x0000000140183F60
Element_140150620* Owner_140183F60::Resize(const unsigned long long& nCount)
{
    pArray->Resize(nCount);
    return pArray->pData;
}
