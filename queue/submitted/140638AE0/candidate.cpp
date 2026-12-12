// Swaps two 32-byte entries of the array at +0x38.

typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; } __m128;

struct Entry32
{
    __m128 vFirst;      // 0x00
    __m128 vSecond;     // 0x10
};

struct EntryArrayOwner
{
    char unk0x00[0x38];     // 0x00
    Entry32* pEntries;      // 0x38
};

template <typename T>
inline void Swap(T& left, T& right)
{
    T tTemp = left;
    left = right;
    right = tTemp;
}

// 0x0000000140638AE0
void sub_0000000140638AE0(EntryArrayOwner* pOwner, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap(pOwner->pEntries[nFirst], pOwner->pEntries[nSecond]);
}
