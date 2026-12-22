// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
struct Entry_140761BE0
{
    int nIndex;                         // 0x000
    char pad004[0x198 - 0x04];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1AC - 0x19A];
    unsigned char b1AC;                 // 0x1AC
    char pad1AD[0x1C0 - 0x1AD];
};

struct Table_140761BE0
{
    char pad000[0x5F8];
    Entry_140761BE0* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};

struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8

// Looks up a handle (table in the top 16 bits, generation in the next 16, index in the low 32) and returns the
// entry's byte at 0x1AC, or 0xFF when the handle is stale or out of range.
// 0x0000000140761BE0
unsigned char sub_0000000140761BE0(unsigned long long nHandle)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_140761BE0* pTable = reinterpret_cast<Table_140761BE0*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pTable->nCount
                                && pTable->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pTable->pEntries, nIndex).nGeneration)
                return At(pTable->pEntries, nIndex).b1AC;
        }
    }
    return 0xFF;
}
