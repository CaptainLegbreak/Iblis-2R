struct Unit
{
    int dwUnitType;                         // 0x00
};
struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_0000000141DD2364;   // 0x0000000141DD2364
extern int g_0000000141C79064;   // 0x0000000141C79064
extern int g_0000000141DD231C;   // 0x0000000141DD231C
extern int g_0000000141DD2398;   // 0x0000000141DD2398
extern int g_0000000141DD2374;   // 0x0000000141DD2374
extern int g_0000000141DEBB30;   // 0x0000000141DEBB30
extern int g_0000000141DEBB34;   // 0x0000000141DEBB34
bool sub_000000014006EE00(int* pX, int* pY);   // 0x000000014006EE00
struct Held_14006F250
{
    bool bFirst;                            // 0x00
    bool bSecond;                           // 0x01
};
int sub_00000001400DBBC0(Unit* pUnit, int nEvent, int nX, int nY, Held_14006F250 tHeld);   // 0x00000001400DBBC0
inline Held_14006F250 GetHeld_14006F250()
{
    Held_14006F250 tHeld = {};
    if (g_0000000141DD231C)
        tHeld.bSecond = true;
    if (g_0000000141DD2398 && (g_0000000141DCF25F || !g_0000000141DCF2EF))
        tHeld.bSecond = true;
    if (g_0000000141DD2374)
        tHeld.bFirst = true;
    return tHeld;
}
extern int g_00000001418E518C;   // 0x00000001418E518C
extern int g_0000000141DD2378;   // 0x0000000141DD2378

// Stops what the mouse was doing and tells the player's unit where, with the keys that are held.
// 0x000000014006F250
void sub_000000014006F250()
{
    const unsigned int nPlayer = g_PlayerIndex;
    g_00000001418E518C = 16;
    g_0000000141DD2378 = 0;
    g_0000000141DD2364 = 0;
    g_0000000141D22FE1[nPlayer].bActive = 0;
    if (g_0000000141C79064)
    {
        Unit* pPlayer = sub_000000014006B290(nPlayer);
        if (pPlayer && pPlayer->dwUnitType == 0)
        {
            int nX = g_0000000141DEBB30;
            int nY = g_0000000141DEBB34;
            if (sub_000000014006EE00(&nX, &nY))
                sub_00000001400DBBC0(pPlayer, 2, nX, nY, GetHeld_14006F250());
        }
    }
}
