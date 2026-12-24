// Copy constructor of an array of 16-byte elements: starts empty, reserves the source's count and copies each element.
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Element_140E83220
{
    unsigned long long aData[2];
};
struct Array_1407A5400;
bool sub_00000001407A5400(Array_1407A5400* pArray, unsigned int nCount);   // 0x00000001407A5400

struct Array_140E83220
{
    Element_140E83220* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Assign(const Element_140E83220* pFrom, unsigned int nNew)
    {
        if (pFrom != pData)
        {
            nCount = 0;
            if (pFrom && nNew)
            {
                if (nNew <= nCapacity || sub_00000001407A5400((Array_1407A5400*)this, nNew))
                {
                    nCount = nNew;
                    if (nNew)
                    {
                        Element_140E83220* pTo = pData;
            int i = 0;
            do
            {
                new (&pTo[i]) Element_140E83220(pFrom[i]);
                ++i;
            } while (i < nNew);
                    }
                }
            }
        }
    }

    Array_140E83220(const Array_140E83220& tOther);
};

// 0x0000000140E83220
Array_140E83220::Array_140E83220(const Array_140E83220& tOther) : pData(nullptr), nCount(0), nCapacity(0)
{
    Assign(tOther.pData, tOther.nCount);
}

