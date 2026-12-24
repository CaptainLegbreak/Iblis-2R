// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
struct Entry_140762480
{
    int nIndex;                         // 0x000
    char pad004[0x170 - 0x04];
    float fValue;                       // 0x170
    char pad174[0x198 - 0x174];
    unsigned short nGeneration;         // 0x198
    char pad19A[0x1C0 - 0x19A];
};
struct Table_140762480
{
    char pad000[0x5F8];
    Entry_140762480* pEntries;          // 0x5F8
    char pad600[0x604 - 0x600];
    int nCount;                         // 0x604
};
struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8

// Whether the bits are those of an ordinary number.
__forceinline bool IsFinite_140762480(float f)
{
    return (*(unsigned int*)&f & 0x7F800000) != 0x7F800000;
}

// Sets one of an entry's two numbers, when the handle is good and the number is finite and not negative.
// 0x0000000140762480
void sub_0000000140762480(unsigned long long nHandle, float fValue)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Table_140762480* pTable = reinterpret_cast<Table_140762480*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)]);
        if (pTable && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            Entry_140762480* pEntries;
            if (nIndex >= 0 && nIndex < pTable->nCount && pTable->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pEntries = pTable->pEntries, nIndex).nGeneration)
            {
                if (IsFinite_140762480(fValue) && !(fValue < 0.0f))
                    At(pEntries, nIndex).fValue = fValue;
            }
        }
    }
}
