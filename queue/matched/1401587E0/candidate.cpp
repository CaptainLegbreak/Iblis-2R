struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};

struct PlayerData_1401587E0
{
    char unk0x000[0x1C8];
    int n1C8;                               // 0x1C8
    int nMode;                              // 0x1CC
    int n1D0;                               // 0x1D0
    int n1D4;                               // 0x1D4
};

struct Unit
{
    int type;                               // 0x00
    char unk0x04[0xC];
    PlayerData_1401587E0* pPlayerData;      // 0x10
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141E28F1A;   // 0x0000000141E28F1A
// iblis: differs read here as volatile: the original loads it into a register before testing it

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
bool sub_0000000140656CC0(int nMethod);   // 0x0000000140656CC0
void sub_00000001401073B0(unsigned int nSlot);   // 0x00000001401073B0

inline int GetMode_1401587E0(Unit* pUnit)
{
    if (pUnit && pUnit->type == 0 && pUnit->pPlayerData)
        return pUnit->pPlayerData->nMode;
    return 0;
}

// For the local player in one of six modes, clears the four mode words; then, unless 0x141E28F1A is set while
// 0x141EBE4B7 is, calls 0x140656CC0(0), and clears the player's slot flag before the slot's pending work.
// 0x00000001401587E0
void sub_00000001401587E0()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    {
        int nMode = GetMode_1401587E0(pPlayer);
        switch (nMode)
        {
        case 19:
        case 22:
        case 43:
        case 47:
        case 64:
        case 65:
            pPlayer->pPlayerData->n1C8 = 0;
            pPlayer->pPlayerData->nMode = 0;
            pPlayer->pPlayerData->n1D0 = 0;
            pPlayer->pPlayerData->n1D4 = 0;
            break;
        }
    }
    if (g_0000000141EBE4B7 && !(*(volatile bool*)&g_0000000141E28F1A))
        sub_0000000140656CC0(0);
    const int nSlot = g_PlayerIndex;
    g_0000000141E12221[static_cast<unsigned int>(nSlot)].bActive = 0;
    sub_00000001401073B0(nSlot);
}
