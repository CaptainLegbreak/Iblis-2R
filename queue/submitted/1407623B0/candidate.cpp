// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
#include <xmmintrin.h>
struct Matrix_1407623B0
{
    __m128 vRow0;
    __m128 vRow1;
    __m128 vRow2;
    __m128 vRow3;
};
struct Entry_1407623B0
{
    int nIndex;                         // 0x000
    char pad004[0xB0 - 0x04];
    Matrix_1407623B0 tMatrix;           // 0x0B0
    char pad0F0[0x198 - 0xF0];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1C0 - 0x19A];
};
struct Table_1407623B0
{
    char pad000[0x5F8];
    Entry_1407623B0* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};
struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8
extern const Matrix_1407623B0 g_00000001416A9550;   // 0x00000001416A9550
// iblis: differs the identity's four rows, read here as one matrix

// Looks up a handle (table in the top 16 bits, generation in the next 16, index in the low 32) and returns the
// entry's matrix, or the identity when the handle is stale or out of range.
// 0x00000001407623B0
Matrix_1407623B0 sub_00000001407623B0(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_1407623B0* pTable = reinterpret_cast<Table_1407623B0*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pTable->nCount
                && pTable->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pTable->pEntries, nIndex).nGeneration)
                return At(pTable->pEntries, nIndex).tMatrix;
        }
    }
    return g_00000001416A9550;
}
