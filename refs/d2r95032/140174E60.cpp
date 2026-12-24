struct Unit;

extern int g_0000000141EDAF5C;                         // 0x0000000141EDAF5C
extern int g_0000000141EDAEA4;                         // 0x0000000141EDAEA4
extern int g_0000000141EDB008;                         // 0x0000000141EDB008
extern int g_PlayerIndex;                             // 0x0000000141EBE5EC
extern Unit* g_0000000141EDAE90;                         // 0x0000000141EDAE90

void sub_0000000140174090();                                         // 0x0000000140174090
// iblis: differs this caller sets no rcx before the call (the original passes nothing), so the pointer argument is not used here
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);              // 0x000000014006DD30
void* GetPlayerData(Unit* pUnit);                             // 0x000000014027D6D0
void sub_00000001400A0E00(int, int);                                 // 0x00000001400A0E00
void sub_00000001401488E0(unsigned char nMessage, int nArg, int nUnitId); // 0x00000001401488E0
Unit* sub_0000000140073B10(int nId);                                 // 0x0000000140073B10
void sub_000000014017FEB0(int nUnitId);                              // 0x000000014017FEB0

// Sets up the local player unit: falls back to sub_14017FEB0 when the unit or its data is missing.
// 0x0000000140174E60
bool sub_0000000140174E60()
{
    sub_0000000140174090();

    Unit* pPlayer = sub_000000014006DD30(g_0000000141EDAF5C, 1);
    if (!pPlayer || !GetPlayerData(pPlayer))
    {
        sub_000000014017FEB0(g_0000000141EDAF5C);
        return true;
    }

    g_0000000141EDAEA4 = 2;
    g_0000000141EDB008 = 1;
    sub_00000001400A0E00(11, 0);
    sub_00000001401488E0(0x38, 2, g_0000000141EDAF5C);
    g_0000000141EDAE90 = sub_0000000140073B10(g_PlayerIndex);
    return true;
}
