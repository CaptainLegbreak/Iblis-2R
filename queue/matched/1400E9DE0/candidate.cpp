// Marks a player's slot as in use: with a unit whose check passes the unit's data goes in first, otherwise the slot is started empty.
struct Unit;
#pragma pack(push, 1)
struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;                    // 0x00
    char pad01[0xF];
};
#pragma pack(pop)
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
int sub_000000014006BC80(Unit* pUnit, void* pA, int nB, int nC, int nD);   // 0x000000014006BC80
void sub_00000001400E9A00(unsigned int nIndex, Unit* pUnit);   // 0x00000001400E9A00
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0

inline bool Check(Unit* pUnit, SlotFlag_0000000141D22FE1* pSlot)
{
    const int nResult = sub_000000014006BC80(pUnit, nullptr, 0, -1, -1);
    pSlot->bActive = false;
    return nResult != 0;
}

// 0x00000001400E9DE0
void sub_00000001400E9DE0(unsigned int nIndex, Unit* pUnit)
{
    SlotFlag_0000000141D22FE1* pSlot = &g_0000000141D22FE1[nIndex];
    if (pUnit)
    {
        const int nResult = sub_000000014006BC80(pUnit, nullptr, 0, -1, -1);
        pSlot->bActive = false;
        if (nResult)
        {
            sub_00000001400E9A00(nIndex, pUnit);
            pSlot->bActive = true;
        }
        else
            sub_00000001400E98D0(nIndex);
        return;
    }
    pSlot->bActive = true;
    sub_00000001400E98D0(nIndex);
}
