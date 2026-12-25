#include "D2Assert.h"
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Owner { int unk0; unsigned int nAct; };   // the act is at 0x04
struct Holder_1401F80B0
{
    void* unk0;
    Owner* pOwner;                          // 0x08
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
D2UnitStrc* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
extern Holder_1401F80B0* g_0000000141C790A8;   // 0x0000000141C790A8
struct ActByte_1400B0D10 { unsigned char nValue; unsigned char nOther; };
extern const ActByte_1400B0D10 g_000000014162F2C9[];   // 0x000000014162F2C9
extern unsigned char g_0000000141DE3090[];   // 0x0000000141DE3090

inline unsigned int GetActN(Owner* p) { if (!p) return 0; return p->nAct; }
inline unsigned int GetAct_1400B0D10()
{
    D2_ASSERT(g_0000000141C790A8);
    Owner* pOwner = g_0000000141C790A8->pOwner;
    int nAct = !pOwner ? 0 : pOwner->nAct; D2_ASSERT(nAct >= 0 && nAct < 4); return nAct;

}

// The act's byte, and the one kept for this index; either pointer may be null.
// 0x00000001400B0D10
void sub_00000001400B0D10(int nIndex, unsigned char* pAct, unsigned char* pValue)
{
    D2UnitStrc* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
        UNITS_GetRoom(pPlayer);
    const unsigned int nAct = GetAct_1400B0D10();
    if (pAct)
        *pAct = g_000000014162F2C9[nAct].nValue;
    if (pValue)
        *pValue = g_0000000141DE3090[nIndex * 3 * 4 / 8];
}
