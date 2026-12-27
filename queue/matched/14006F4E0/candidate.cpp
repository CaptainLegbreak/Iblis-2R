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
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);
inline Held_14006F250 GetHeld_14006F4E0()
{
    Held_14006F250 tHeld;
    tHeld.bSecond = (GetKeyState(0x11) & 0x8000) != 0;
    tHeld.bFirst = (GetKeyState(0x10) & 0x8000) != 0;
    return tHeld;
}
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern int g_0000000141DE5690;   // 0x0000000141DE5690
bool sub_000000014006EFD0();   // 0x000000014006EFD0
bool sub_000000014012DFF0();   // 0x000000014012DFF0
// iblis: differs the result is tested here
struct Slot_14006F4E0
{
    char pad00[0x2C];
    int aFirst[2];                          // 0x2C
    int aSecond[2];                         // 0x34
    int nFirst;                             // 0x3C
    int nSecond;                            // 0x40
    char pad44[0xB8 - 0x44];
};
struct Slots_14006F4E0
{
    Slot_14006F4E0 aSlots[8];               // 0x00
};
struct Registry_1400BD800
{
    char pad000[0xD28];
    Slots_14006F4E0 tSlots;                 // 0xD28
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
struct sub_00000001400BFC70_Handle;
void sub_00000001400BFC70(void* pUnread, sub_00000001400BFC70_Handle* pHandle, int* pValue, bool bFlag);   // 0x00000001400BFC70
struct Event_14006F4E0
{
    int n00;                                // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    unsigned int nPlayer;                   // 0x0C
};

// Tells the player's unit where the pointer is, with the keys that are held.
// 0x000000014006F4E0
bool sub_000000014006F4E0(const Event_14006F4E0* pEvent)
{
    if (!sub_000000014006EFD0())
        return false;
    const unsigned int nPlayer = g_PlayerIndex;
    g_00000001418E5488 = 16;
    g_0000000141DD2370 = 0;
    g_0000000141DD2364 = 0;
    g_0000000141D22FE1[nPlayer].bActive = 0;
    if (!g_0000000141C79064)
        return false;
    Unit* pPlayer = sub_000000014006B290(nPlayer);
    const Held_14006F250 tHeld = GetHeld_14006F4E0();
    if (pPlayer && pPlayer->dwUnitType == 0)
    {
        int nX = pEvent->nX;
        int nY = pEvent->nY;
        if (sub_000000014006EE00(&nX, &nY))
            g_0000000141DD2370 = sub_00000001400DBBC0(pPlayer, 5, nX, nY, tHeld);
    }
    return true;
}
