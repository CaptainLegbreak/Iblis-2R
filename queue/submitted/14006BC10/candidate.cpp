typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char a08[0x1BD - 0x08];
    uint8_t nVersion;                       // 0x1BD
};
struct D2TxtRecord_0000000140254330
{
    char a000[0x127];
    uint8_t nFlags;                       // 0x127
    char a128[0x40];
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
void* sub_00000001400E9820(unsigned int nPlayer);   // 0x00000001400E9820
D2TxtRecord_0000000140254330* sub_0000000140254330(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140254330

// Whether the unit is the one the player has selected; an object of a kind that is marked for it never counts.
// 0x000000014006BC10
int sub_000000014006BC10(D2UnitStrc* pUnit)
{
    D2UnitStrc* const pSelected = static_cast<D2UnitStrc*>(sub_00000001400E9820(g_PlayerIndex));
    if (pSelected && pSelected->dwUnitType == 2 && (sub_0000000140254330(!pUnit ? (uint8_t)0 : pUnit->nVersion, pSelected->dwClassId)->nFlags & 0x80))
        return 0;
    return pSelected == pUnit;
}
