// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
    unsigned long long m128_u64[2];
};

struct Entry_140762340
{
    int nIndex;                         // 0x000
    char pad004[0x70 - 0x04];
    __m128 vValue;                      // 0x070
    char pad080[0x198 - 0x80];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1C0 - 0x19A];
};

struct Table_140762340
{
    char pad000[0x5F8];
    Entry_140762340* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};

struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8
extern const __m128 g_0000000141659BE0;   // 0x0000000141659BE0

// Looks up a handle (table in the top 16 bits, generation in the next 16, index in the low 32) and returns the
// entry's vector, or the default vector when the handle is stale or out of range.
// 0x0000000140762340
__m128 sub_0000000140762340(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_140762340* pTable = reinterpret_cast<Table_140762340*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pTable->nCount
                                && pTable->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pTable->pEntries, nIndex).nGeneration)
                return At(pTable->pEntries, nIndex).vValue;
        }
    }
    return g_0000000141659BE0;
}
