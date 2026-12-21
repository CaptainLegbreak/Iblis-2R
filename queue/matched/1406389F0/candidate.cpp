struct alignas(16) Entry_00000001406389F0
{
    float aValues[28];
};

template <class T>
inline void Swap_00000001406389F0(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}

struct Owner_00000001406389F0
{
    char aUnk00[0x38];
    Entry_00000001406389F0* pEntries;       // 0x38
};

// Swaps entries nFirst and nSecond (0x70 bytes each) of the owner's array.
// 0x00000001406389F0
void sub_00000001406389F0(Owner_00000001406389F0* pOwner, unsigned long long nFirst, unsigned long long nSecond)
{
    Swap_00000001406389F0(pOwner->pEntries[nFirst], pOwner->pEntries[nSecond]);
}
