inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct TripleArray_1407EFEA0;
bool sub_00000001407EFEA0(TripleArray_1407EFEA0* pArray, unsigned int nCount);   // 0x00000001407EFEA0

struct Element_140F07730
{
    unsigned long long a[3];
};

struct Array_140F07730
{
    Element_140F07730* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    static __forceinline void Construct(Element_140F07730* pTo, const Element_140F07730* pFrom, unsigned int nNew)
    {
        if (nNew)
        {
                        int i = 0;
                        do
                        {
                            new (&pTo[i]) Element_140F07730(pFrom[i]);
                            ++i;
                        } while (i < nNew);
        }
    }
    __forceinline void Assign(const Element_140F07730* pFrom, unsigned int nNew)
    {
        Element_140F07730* pTo = pData;
        if (pFrom != pTo)
        {
            nCount = 0;
            if (pFrom && nNew)
            {
                if (nNew > nCapacity)
                {
                    if (!sub_00000001407EFEA0((TripleArray_1407EFEA0*)this, nNew))
                        return;
                    pTo = pData;
                }
                nCount = nNew;
                Construct(pTo, pFrom, nNew);
            }
        }
    }

    Array_140F07730(const Array_140F07730& tOther);
};

// Copy constructor: starts empty, reserves the source's count and copies each element.
// 0x0000000140F07730
Array_140F07730::Array_140F07730(const Array_140F07730& tOther) : pData(nullptr), nCount(0), nCapacity(0)
{
    Assign(tOther.pData, tOther.nCount);
}

