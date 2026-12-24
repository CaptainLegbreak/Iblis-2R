#include <string.h>
#include <memory>

struct Gap_1409C6AE0
{
    void** pFirst;                              // 0x00
    void** pInitialized;                        // 0x08
    void** pLast;                               // 0x10
};
struct Vector_1409C6930
{
    void** pData;                               // 0x00
    unsigned long long nSize;                   // 0x08

    void** begin() { return pData; }
    void** end() { return pData + nSize; }
    Gap_1409C6AE0 InsertGap(void** pWhere, unsigned long long nCount);   // 0x00000001409C6AE0

    __forceinline void Erase(void** pFirst, void** pLast)
    {
        if (pFirst != pLast)
        {
            long long nTail = end() - pLast;
            memcpy(pFirst, pLast, nTail * sizeof(void*));
            nSize = (pFirst + nTail) - pData;
        }
    }
    void Resize(unsigned long long nCount, void* const& pValue);
};

inline void Fill(void** pFirst, void** pLast, void* const& pValue) { for (long long n = pLast - pFirst; n > 0; --n) { *pFirst = pValue; ++pFirst; } }
inline void** Fill2(void** pFirst, void** pLast, void* const& pValue) { for (; pFirst != pLast; ++pFirst) ::new ((void*)pFirst) (void*)(pValue); return pFirst; }
// Grows or shrinks to nCount elements; new ones are copies of the value.
// 0x00000001409C6930
void Vector_1409C6930::Resize(unsigned long long nCount, void* const& pValue)
{
    const unsigned long long nOld = nSize;
    if (nCount < nOld)
        Erase(pData + nCount, end());
    else if (nCount > nOld)
    {
        Gap_1409C6AE0 tGap = InsertGap(pData + nOld, nCount - nOld);
        void** q = tGap.pInitialized;
        Fill(tGap.pFirst, q, pValue);
        Fill2(q, tGap.pLast, pValue);
    }
}
