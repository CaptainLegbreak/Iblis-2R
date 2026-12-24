// Sets the float at 0x170 of the entry a handle names, when the handle is still valid and the value is finite
// and not negative.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
struct Entry_1406F2780
{
    int nIndex;                             // 0x000
    char unk0x004[0x16C];
    float f170;                             // 0x170
    float f174;                             // 0x174
    char unk0x178[0x20];
    unsigned short nGeneration;             // 0x198
    char unk0x19A[0x26];
};

struct Pool_1406F2780
{
    char unk0x000[0x5F8];
    Entry_1406F2780* pEntries;              // 0x5F8
    char unk0x600[4];
    int nCount;                             // 0x604
};

struct Item;
extern Item** g_00000001418A7498;   // 0x00000001418A7498

__forceinline bool IsFinite_1406F2780(float fValue)
{
    return (*reinterpret_cast<unsigned int*>(&fValue) & 0x7F800000) != 0x7F800000;
}

// 0x00000001406F2780
void sub_00000001406F2780(unsigned long long nHandle, float fValue)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Pool_1406F2780* pPool = reinterpret_cast<Pool_1406F2780*>(g_00000001418A7498[(unsigned short)(nHandle >> 48)]);
        if (pPool && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pPool->nCount
                && pPool->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pPool->pEntries, nIndex).nGeneration)
            {
                if (IsFinite_1406F2780(fValue) && !(fValue < 0.0f))
                    At(pPool->pEntries, nIndex).f170 = fValue;
            }
        }
    }
}
