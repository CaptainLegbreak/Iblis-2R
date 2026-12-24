inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct TripleArray_14077ED80;
bool sub_000000014077ED80(TripleArray_14077ED80* pArray, unsigned int nCount);   // 0x000000014077ED80

struct Element_140E83400
{
    unsigned long long a[3];
};

struct Array_140E83400
{
    Element_140E83400* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    static __forceinline void Construct(Element_140E83400* pTo, const Element_140E83400* pFrom, unsigned int nNew)
    {
        if (nNew)
        {
                        int i = 0;
                        do
                        {
                            new (&pTo[i]) Element_140E83400(pFrom[i]);
                            ++i;
                        } while (i < nNew);
        }
    }
    __forceinline void Assign(const Element_140E83400* pFrom, unsigned int nNew)
    {
        Element_140E83400* pTo = pData;
        if (pFrom != pTo)
        {
            nCount = 0;
            if (pFrom && nNew)
            {
                if (nNew > nCapacity)
                {
                    if (!sub_000000014077ED80((TripleArray_14077ED80*)this, nNew))
                        return;
                    pTo = pData;
                }
                nCount = nNew;
                Construct(pTo, pFrom, nNew);
            }
        }
    }

    Array_140E83400(const Array_140E83400& tOther);
};

// Copy constructor: starts empty, reserves the source's count and copies each element.
// 0x0000000140E83400
Array_140E83400::Array_140E83400(const Array_140E83400& tOther) : pData(nullptr), nCount(0), nCapacity(0)
{
    Assign(tOther.pData, tOther.nCount);
}

