// 0x0000000140765DC0: resolves a handle (table in the top 16 bits, generation in bits 32-47, slot in the low 32)
// to its entry's value, or to the shared default value when the handle is stale or out of range.

// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
struct Value_140765DC0
{
    char aData[0x60];
};

struct Entry_140765DC0
{
    char pad00[0x28];
    Value_140765DC0 tValue;                 // 0x28
    int nIndex;                             // 0x88
    int pad8C;
    unsigned short nGeneration;             // 0x90
    char pad92[0x0E];
};

struct Table_140765DC0
{
    char pad000[0x628];
    Entry_140765DC0* pEntries;              // 0x628
    int nCapacity;                          // 0x630
    int nCount;                             // 0x634
};

struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8
extern Value_140765DC0 g_0000000141F6FE48;   // 0x0000000141F6FE48

// The value a handle names (index in bits 0-31, generation in 32-47, table in 48-63), or the empty value when it is stale.
// 0x0000000140765DC0
Value_140765DC0* sub_0000000140765DC0(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_140765DC0* pTable = reinterpret_cast<Table_140765DC0*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pTable->nCount
                && pTable->pEntries[nIndex].nIndex == nIndex
                && (unsigned short)(nHandle >> 32) == At(pTable->pEntries, nIndex).nGeneration)
                return &pTable->pEntries[nIndex].tValue;
        }
    }
    return &g_0000000141F6FE48;
}
