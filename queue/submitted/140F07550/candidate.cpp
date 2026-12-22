// Copy constructor of an array of 16-byte elements: starts empty, reserves the source's count and copies each element.
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Element_140F07550
{
    unsigned long long aData[2];
};
struct Array_140816520;
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

struct Array_140F07550
{
    Element_140F07550* pData;               // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Assign(const Element_140F07550* pFrom, unsigned int nNew)
    {
        if (pFrom != pData)
        {
            nCount = 0;
            if (pFrom && nNew)
            {
                if (nNew <= nCapacity || sub_0000000140816520((Array_140816520*)this, nNew))
                {
                    nCount = nNew;
                    if (nNew)
                    {
                        Element_140F07550* pTo = pData;
            int i = 0;
            do
            {
                new (&pTo[i]) Element_140F07550(pFrom[i]);
                ++i;
            } while (i < nNew);
                    }
                }
            }
        }
    }

    Array_140F07550(const Array_140F07550& tOther);
};

// 0x0000000140F07550
Array_140F07550::Array_140F07550(const Array_140F07550& tOther) : pData(nullptr), nCount(0), nCapacity(0)
{
    Assign(tOther.pData, tOther.nCount);
}

