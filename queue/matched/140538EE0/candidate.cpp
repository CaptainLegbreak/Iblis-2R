// Swaps two 12-byte entries of the array at +0x38 (std::swap, defined here as the library's).
struct sub_0000000140538EE0_Entry
{
    float fX;                               // 0x00
    float fY;                               // 0x04
    int nValue;                             // 0x08
};

struct sub_0000000140538EE0_Owner
{
    char pad0x00[0x38];
    sub_0000000140538EE0_Entry* pEntries;   // 0x38
};

namespace std
{
template <class T>
inline void swap(T& tLeft, T& tRight)
{
    T tTemp = tLeft;
    tLeft = tRight;
    tRight = tTemp;
}
}

// 0x0000000140538EE0
void sub_0000000140538EE0(sub_0000000140538EE0_Owner* pOwner, unsigned long long nFirst, unsigned long long nSecond)
{
    std::swap(pOwner->pEntries[nFirst], pOwner->pEntries[nSecond]);
}
