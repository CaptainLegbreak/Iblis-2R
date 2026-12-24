// 0x00000001406F60C0: resolves a handle (table in the top 16 bits, generation in bits 32-47, slot in the low 32)
// to its entry's value, or to the shared default value when the handle is stale or out of range.

// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
struct Value_1406F60C0
{
    char aData[0x60];
};

struct Entry_1406F60C0
{
    char pad00[0x28];
    Value_1406F60C0 tValue;                 // 0x28
    int nIndex;                             // 0x88
    int pad8C;
    unsigned short nGeneration;             // 0x90
    char pad92[0x0E];
};

struct Table_1406F60C0
{
    char pad000[0x628];
    Entry_1406F60C0* pEntries;              // 0x628
    int nCapacity;                          // 0x630
    int nCount;                             // 0x634
};

struct Item;
extern Item** g_00000001418A7498;   // 0x00000001418A7498
extern Value_1406F60C0 g_0000000141E80BA8;   // 0x0000000141E80BA8

// The value a handle names (index in bits 0-31, generation in 32-47, table in 48-63), or the empty value when it is stale.
// 0x00000001406F60C0
Value_1406F60C0* sub_00000001406F60C0(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_1406F60C0* pTable = reinterpret_cast<Table_1406F60C0*>(g_00000001418A7498[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pTable->nCount
                && pTable->pEntries[nIndex].nIndex == nIndex
                && (unsigned short)(nHandle >> 32) == At(pTable->pEntries, nIndex).nGeneration)
                return &pTable->pEntries[nIndex].tValue;
        }
    }
    return &g_0000000141E80BA8;
}
