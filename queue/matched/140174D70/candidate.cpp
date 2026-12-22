// Clears any pending entry (closing it when it is still listed), runs the reset step, then: with the player unit and
// its player data, enters state 2, sends message 0x38 for it and caches the player's unit; otherwise drops to state 0
// for that unit id. Always true.
#pragma pack(push, 4)
struct Entry_140610610
{
    char pad00[0x0C];
    void* pKey;                                 // 0x0C
    char aUnk14[0x3c - 0x14];
    int nState;                                 // 0x3C
};
#pragma pack(pop)

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8
extern int g_0000000141EDB00C;   // 0x0000000141EDB00C
extern void* g_0000000141EDB010;   // 0x0000000141EDB010
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern int g_0000000141EDB008;   // 0x0000000141EDB008
struct Unit;
extern Unit* g_0000000141EDAE90;   // 0x0000000141EDAE90
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

void StopEntry(Entry_140610610* pEntry);   // 0x000000014010D5D0
void sub_0000000140174090();   // 0x0000000140174090
// iblis: differs called with no argument here; the function ignores its one parameter
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* GetPlayerData(Unit*); // 0x000000014027D6D0
void sub_00000001400A0E00(int, int);   // 0x00000001400A0E00
void sub_00000001400A1070(int, int);   // 0x00000001400A1070
void sub_00000001401488E0(unsigned char nMessage, int nArg, int nUnitId); // 0x00000001401488E0
void sub_000000014017FEB0(int nUnitId);   // 0x000000014017FEB0
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10

inline Entry_140610610** FindEntry_140174D70(Entry_140610610** pp, Entry_140610610** ppEnd, void* pKey)
{
    for (; pp != ppEnd; ++pp)
    {
        if ((*pp)->pKey == pKey)
            break;
    }
    return pp;
}

// 0x0000000140174D70
bool sub_0000000140174D70()
{
    if (g_0000000141EDB00C)
    {
        if (g_0000000141EDB010)
        {
            Entry_140610610** ppEnd = g_0000000141E122A0 + g_0000000141E122A8;
            Entry_140610610** ppFound = FindEntry_140174D70(g_0000000141E122A0, ppEnd, g_0000000141EDB010);
            if (ppFound != ppEnd)
                StopEntry(*ppFound);
            g_0000000141EDB010 = nullptr;
        }
        g_0000000141EDB00C = 0;
    }
    sub_0000000140174090();
    Unit* pUnit = sub_000000014006DD30(g_0000000141EDAF5C, 1);
    if (pUnit && GetPlayerData(pUnit))
    {
        g_0000000141EDAEA4 = 2;
        g_0000000141EDB008 = 0;
        sub_00000001400A0E00(11, 0);
        sub_00000001401488E0(0x38, 1, g_0000000141EDAF5C);
        g_0000000141EDAE90 = sub_0000000140073B10(g_PlayerIndex);
        return true;
    }
    g_0000000141EDAEA4 = 0;
    sub_000000014017FEB0(g_0000000141EDAF5C);
    sub_00000001400A1070(8, 0);
    return true;
}
