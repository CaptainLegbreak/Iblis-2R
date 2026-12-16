struct Unit
{
    char _unk0x00[0x8];
    unsigned int id;   // 0x08
};

struct sub_0000000140CEDC90_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140CEDC90_Link* pNext;
};

struct Settings_077F30
{
    char pad0[0x5C];
    unsigned char n5C;                      // 0x5C
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern sub_0000000140CEDC90_Link* g_0000000141ED9CA8;   // 0x0000000141ED9CA8
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_0000000141D68240;   // 0x0000000141D68240
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10

// Whether action nType is allowed: 0x15 needs the flag at 0x141D68240, 0x1E needs the setting at 0x5C to be off and
// the local player's unit to have an active link; anything else is allowed.
// 0x00000001401F0560
bool sub_00000001401F0560(int nType)
{
    switch (nType)
    {
    case 0x15:
        return g_0000000141D68240 != 0;
    default:
        return true;
    case 0x1E:
        if (g_0000000141E11688 && g_0000000141E11688->n5C == 1)
            return false;
        {
            Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
            if (!pPlayer)
                return false;
            sub_0000000140CEDC90_Link* pLink = g_0000000141ED9CA8;
            const unsigned int dwOwnerId = pPlayer->id;
            while (pLink && !(pLink->nType == 7 && pLink->dwOwnerId == dwOwnerId && pLink->nState == 0))
                pLink = pLink->pNext;
            if (!pLink || pLink->dwUnitId == 0xFFFFFFFF)
                return false;
        }
        return true;
    }
}
