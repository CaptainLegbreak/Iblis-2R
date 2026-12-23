// A view of an array, indexed by a 64-bit position.
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }

// Sets the float at 0x174 of the entry a handle names, when the handle is still valid and the value is finite
// and not negative.
struct Entry_140762510
{
    int nIndex;                             // 0x000
    char unk0x004[0x16C];
    float f170;                             // 0x170
    float f174;                             // 0x174
    char unk0x178[0x20];
    unsigned short nGeneration;             // 0x198
    char unk0x19A[0x26];
};

struct Pool_140762510
{
    char unk0x000[0x5F8];
    Entry_140762510* pEntries;              // 0x5F8
    char unk0x600[4];
    int nCount;                             // 0x604
};

extern Pool_140762510** g_00000001419966F8;   // 0x00000001419966F8

struct Handle_140762510
{
    int nIndex;                             // 0x00
    unsigned short nGeneration;             // 0x04
    unsigned short nPool;                   // 0x06
};

__forceinline bool IsFinite_140762510(float fValue)
{
    return (*reinterpret_cast<unsigned int*>(&fValue) & 0x7F800000) != 0x7F800000;
}

// 0x0000000140762510
void sub_0000000140762510(Handle_140762510 tHandle, float fValue)
{
    if (0x800 > tHandle.nPool)
    {
        Pool_140762510* pPool = g_00000001419966F8[tHandle.nPool];
        if (pPool && (unsigned int)tHandle.nIndex != 0xFFFFFFFF && tHandle.nIndex >= 0 && tHandle.nIndex < pPool->nCount)
        {
            const int nIndex = tHandle.nIndex;
            if (pPool->pEntries[nIndex].nIndex == tHandle.nIndex && tHandle.nGeneration == At(pPool->pEntries, nIndex).nGeneration)
            {
                if (IsFinite_140762510(fValue) && !(fValue < 0.0f))
                    At(pPool->pEntries, nIndex).f174 = fValue;
            }
        }
    }
}
