// Sets the float at 0x170 of the entry a handle names, when the handle is still valid and the value is finite
// and not negative.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
struct Entry_140762480
{
    int nIndex;                             // 0x000
    char unk0x004[0x16C];
    float f170;                             // 0x170
    float f174;                             // 0x174
    char unk0x178[0x20];
    unsigned short nGeneration;             // 0x198
    char unk0x19A[0x26];
};

struct Pool_140762480
{
    char unk0x000[0x5F8];
    Entry_140762480* pEntries;              // 0x5F8
    char unk0x600[4];
    int nCount;                             // 0x604
};

struct Item;
extern Item** g_00000001419966F8;   // 0x00000001419966F8

__forceinline bool IsFinite_140762480(float fValue)
{
    return (*reinterpret_cast<unsigned int*>(&fValue) & 0x7F800000) != 0x7F800000;
}

// 0x0000000140762480
void sub_0000000140762480(unsigned long long nHandle, float fValue)
{
    if (0x800 > (unsigned short)(nHandle >> 48))
    {
        Pool_140762480* pPool = reinterpret_cast<Pool_140762480*>(g_00000001419966F8[(unsigned short)(nHandle >> 48)]);
        if (pPool && (unsigned int)nHandle != 0xFFFFFFFF)
        {
            int nIndex = (int)nHandle;
            if (nIndex >= 0 && nIndex < pPool->nCount
                && pPool->pEntries[nIndex].nIndex == nIndex && (unsigned short)(nHandle >> 32) == At(pPool->pEntries, nIndex).nGeneration)
            {
                if (IsFinite_140762480(fValue) && !(fValue < 0.0f))
                    At(pPool->pEntries, nIndex).f170 = fValue;
            }
        }
    }
}
