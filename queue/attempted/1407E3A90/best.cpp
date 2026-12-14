typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Array_1407E3A90;
bool sub_00000001407E47E0(Array_1407E3A90* pArray, unsigned int nCapacity);   // 0x00000001407E47E0

struct Array_1407E3A90
{
    int* pData;                     // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nCapacity;         // 0x0C

    Array_1407E3A90& operator=(const Array_1407E3A90& tOther);
};

inline void Construct_1407E3A90(int* pDest, const int& nValue)
{
    if (pDest)
        *pDest = nValue;
}

// Copy assignment of an int array: reserves room for the other array's count and copies its elements.
// 0x00000001407E3A90
Array_1407E3A90& Array_1407E3A90::operator=(const Array_1407E3A90& tOther)
{
    if (&tOther != this)
    {
        unsigned int nNew = tOther.nCount;
        int* pSource = tOther.pData;
        if (pSource != pData)
        {
            nCount = 0;
            if (pSource && nNew)
            {
                if (nNew <= nCapacity || sub_00000001407E47E0(this, nNew))
                {
                    int* pDest = pData;
                    nCount = nNew;
                    for (unsigned int i = 0; i < nNew; ++i, ++pDest)
                        Construct_1407E3A90(pDest, pSource[pDest - pData]);
                }
            }
        }
    }
    return *this;
}
