typedef unsigned char uint8_t;
struct Unit;
struct MonsterText_1401E2C00
{
    char pad000[0x9C];
    uint8_t nCount;                         // 0x9C
};
struct Npc_1401E2C00
{
    char pad000[0x10];
    MonsterText_1401E2C00* pText;           // 0x10
};
struct Panel_1401E2C00
{
    char pad000[0x608];
    Npc_1401E2C00* pNpc;                    // 0x608
};
struct Inventory
{
    unsigned int signature;                // 0x00
    char pad04[0x40 - 0x04];
    Unit* cursor;                      // 0x40
};
struct Request_14013D160
{
    int nUnitId;                            // 0x00
    bool bPending;                          // 0x04
};
struct Widget;
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nVirtKey);
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
Widget* sub_00000001401A98F0();   // 0x00000001401A98F0
Unit* sub_0000000140243190(Unit* pPlayer);   // 0x0000000140243190
uint8_t sub_00000001401A79E0(Widget* pRoot);   // 0x00000001401A79E0
// iblis: differs this unit declares it on its own view of the same types
Unit* sub_00000001401E2730();   // 0x00000001401E2730
void sub_000000014013EDE0(const Unit* pNpc, const Unit* pOther, unsigned char nParamA, unsigned char nParamB);   // 0x000000014013EDE0
bool sub_000000014013D160(uint8_t nSlot, Unit* pTarget, Request_14013D160* pRequest);   // 0x000000014013D160
struct sub_0000000140226610_Target;
int sub_00000001400AC000(sub_0000000140226610_Target* pTarget);   // 0x00000001400AC000
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141DDF001;   // 0x0000000141DDF001
extern bool g_0000000141DDF016;   // 0x0000000141DDF016

template <class T> static __forceinline T Min(T a, T b) { return b < a ? b : a; }
static __forceinline uint8_t GetCount(const Npc_1401E2C00* pNpc) { if (!pNpc) return 0; return pNpc->pText->nCount; }
static __forceinline Unit* GetCursorItem(Unit* pPlayer)
{
    if (!pPlayer) return nullptr;
    Inventory* pInventory = (Inventory*)sub_0000000140236970(pPlayer);
    if (!pInventory || pInventory->signature != 0x1020304)
        return nullptr;
    return pInventory->cursor;
}
static __forceinline int IsKeyDown(int nKey) { return (unsigned int)GetKeyState(nKey) >> 15 & 1; }

// Takes an item from the vendor or donates it: mode 1 to the inventory, mode 2 to the open stash tab.
static __forceinline void Take(Panel_1401E2C00* pPanel, uint8_t nMode, uint8_t nCount)
{
    Npc_1401E2C00* const pNpc = pPanel->pNpc;
    Unit* const pUnit = sub_00000001401E2730();
    if (!pNpc || !pNpc->pText->nCount)
        return;
    sub_000000014013EDE0(reinterpret_cast<Unit*>(pNpc), pUnit, nMode, nCount);
    SOUNDINST_PlaySound(sub_00000001400AC000(reinterpret_cast<sub_0000000140226610_Target*>(pNpc)), nullptr, nullptr, nullptr, false);
}
static __forceinline bool IsSharedTab()
{
    Widget* const pRoot = sub_00000001401A98F0();
    if (!sub_0000000140243190(sub_000000014006B290(g_PlayerIndex)) || !pRoot)
        return false;
    switch (sub_00000001401A79E0(pRoot))
    {
    case 2:
    case 3:
    case 4:
        return true;
    }
    return false;
}

// Ctrl-click takes at most three from the panel's stack into the inventory, and with Shift into a shared stash tab.
// 0x00000001401E2C00
void sub_00000001401E2C00(Panel_1401E2C00* pPanel)
{
    Npc_1401E2C00* const pNpc = pPanel->pNpc;
    const uint8_t nCount = Min<uint8_t>(GetCount(pNpc), 3);
    if (GetCursorItem(sub_000000014006B290(g_PlayerIndex)) || !nCount)
        return;
    if (IsKeyDown(0x11))
    {
        if (IsKeyDown(0x10) && IsSharedTab())
        {
            Take(pPanel, 2, nCount);
            return;
        }
        Request_14013D160 tRequest;
        
        if (g_0000000141DDF001)
        {
            tRequest.bPending = false;
            if (sub_000000014013D160(0, reinterpret_cast<Unit*>(pNpc), &tRequest) && !g_0000000141DDF016)
            {
                Take(pPanel, 1, nCount);
                return;
            }
        }
    }
    SOUNDINST_PlaySound(3, nullptr, nullptr, nullptr, false);
}
