typedef unsigned long long size_t;
struct SlotTag_1407E9AB0 {};
inline void* __cdecl operator new(size_t, void* pWhere, SlotTag_1407E9AB0) noexcept { return pWhere; }

struct Array_1407EA450;

bool sub_00000001407EA450(Array_1407EA450* pThis, unsigned int nCapacity);   // 0x00000001407EA450
void sub_00000001407E6130(void* pMemory, int nValue, int nSize);   // 0x00000001407E6130

struct Array_1407EA450
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// Sets the array of pointers to nSize entries: drops the ones past it, or grows the storage and clears the new ones.
// 0x00000001407E9AB0
bool sub_00000001407E9AB0(Array_1407EA450* pThis, unsigned int nSize)
{
    unsigned int nOld = pThis->nSize;
    if (nSize < nOld)
    {
        sub_00000001407E6130(pThis->pData, nSize, nOld);
    }
    else if (nSize > nOld)
    {
        unsigned int nCapacity = pThis->nCapacity;
        if (nCapacity == 0)
        {
            if (!sub_00000001407EA450(pThis, nSize))
                return false;
        }
        else if (nSize > nCapacity)
        {
            unsigned int nGrow = !nSize ? 8 : nSize + 8 + (nSize >> 1);
            if (nGrow < nSize || !sub_00000001407EA450(pThis, nGrow))
                return false;
        }
        long long nDiff = (int)(nOld - nSize);
        if (nDiff < 0)
        {
            void** pEntry = static_cast<void**>(pThis->pData) + (nSize + nDiff);
            for (long long n = -nDiff; n; --n, ++pEntry)
                new (pEntry, SlotTag_1407E9AB0()) void*(nullptr);
        }
    }
    pThis->nSize = nSize;
    return true;
}
