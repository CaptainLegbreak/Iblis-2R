// When the unit is the local player's, records the pause reason and tells the UI that the platform disconnected.
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
void sub_0000000140073650(int nEvent);          // 0x0000000140073650

struct Message
{
    unsigned long long pVtbl;                   // 0x00
    unsigned long long action;                  // 0x08
    void* data;                                 // 0x10
    bool flag;                                  // 0x18
};
struct UI
{
    void** table;                               // 0x00
    char pad[0xD0];
    bool bD8;                                   // 0xD8
};
struct Player_1400621F0
{
    unsigned char nFlags;                       // 0x00
    char pad01[0xA7];
};
struct Unit_1400621F0
{
    char pad00[0x0C];
    unsigned int nPlayer;                       // 0x0C
};

extern int g_PlayerIndex;                       // 0x0000000141DD2314
extern char g_0000000141D3AA00[672];            // 0x0000000141D3AA00
extern int g_0000000141C7909C;                  // 0x0000000141C7909C
extern UI* g_0000000141E076A8;                  // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// 0x00000001400621F0
bool sub_00000001400621F0(Unit_1400621F0* pUnit)
{
    if (pUnit->nPlayer == g_PlayerIndex)
    {
        Player_1400621F0* pPlayer = reinterpret_cast<Player_1400621F0*>(g_0000000141D3AA00) + pUnit->nPlayer;
        if (!pPlayer || !(pPlayer->nFlags & 2))
        {
            if (g_0000000141C7909C)
                sub_0000000140073650(8);
            UI* pUI = g_0000000141E076A8;
            if (!pUI || pUI->bD8)
            {
                auto action = sub_000000014005FAB0("latformDisconnect", 0xaf640d4c86023fcfull);
                auto target = sub_000000014005FAB0("ystemMessage", 0xaf640e4c86024182ull);
                Message m;
                m.data = nullptr;
                m.flag = true;
                m.pVtbl = target;
                m.action = action;
                if (pUI)
                {
                    using Dispatch = void(*)(UI*, Message*);
                    reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
                }
                if (m.data)
                {
                    using Free = void(*)(void*, void*);
                    auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
                    reinterpret_cast<Free>((*a)[4])(a, m.data);
                }
            }
        }
    }
    return true;
}
