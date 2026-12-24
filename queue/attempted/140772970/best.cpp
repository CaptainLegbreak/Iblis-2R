typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct Array_140772970;
bool sub_00000001407736C0(Array_140772970* pArray, unsigned int nCapacity);   // 0x00000001407736C0

struct Array_140772970
{
    int* pData;                     // 0x00
    unsigned int nCount;            // 0x08
    unsigned int nCapacity;         // 0x0C

    Array_140772970& operator=(const Array_140772970& tOther);
};

inline void Construct_140772970(int* pDest, const int& nValue)
{
    if (pDest)
        *pDest = nValue;
}

// Copy assignment of an int array: reserves room for the other array's count and copies its elements.
// 0x0000000140772970
Array_140772970& Array_140772970::operator=(const Array_140772970& tOther)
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
                if (nNew <= nCapacity || sub_00000001407736C0(this, nNew))
                {
                    int* pDest = pData;
                    nCount = nNew;
                    for (unsigned int i = 0; i < nNew; ++i, ++pDest)
                        Construct_140772970(pDest, pSource[pDest - pData]);
                }
            }
        }
    }
    return *this;
}
