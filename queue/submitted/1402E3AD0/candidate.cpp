//
#include <array>
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char a04[0xC];
    struct Data_1402E3AD0* p10;                        // 0x10
};
struct Holders_1402E3AD0
{
    char a00[8];
    typedef std::array<void*, 8> Array;
    Array apHolders;                     // 0x08
};
struct Data_1402E3AD0
{
    char a00[0xD0];
    Holders_1402E3AD0* pHolders;            // 0xD0
};
void* sub_00000001400D20D0(D2UnitStrc* pUnit);   // 0x00000001400D20D0

typedef Holders_1402E3AD0::Array Array;
inline Array* GetHolders(D2UnitStrc* pItem) { return pItem->dwUnitType == 4 ? &pItem->p10->pHolders->apHolders : nullptr; }
inline int IndexOf(const Array& a, void* v)
{
    for (auto it = a.begin(); it != a.end(); ++it)
        if (*it == v)
            return (int)(it - a.begin());
    return -1;
}

// Whether the player's record is among the eight that the item lists.
// 0x00000001402E3AD0
bool sub_00000001402E3AD0(D2UnitStrc* pPlayer, D2UnitStrc* pItem)
{
    void* const pRecord = sub_00000001400D20D0(pPlayer);
    Holders_1402E3AD0* const pHolders = pItem->p10->pHolders;
    if (!pHolders)
        return false;
    Array& a = *GetHolders(pItem);
    const int n = IndexOf(a, pRecord);
    if (n < 0 || n >= 8) return false; return true;
}
