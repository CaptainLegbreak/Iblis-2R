// When the unit is the local player's, records the pause reason and tells the UI that the platform disconnected.
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
void sub_000000014007F750(int nEvent);          // 0x000000014007F750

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
struct Player_1400673E0
{
    unsigned char nFlags;                       // 0x00
    char pad01[0xA7];
};
struct Unit_1400673E0
{
    char pad00[0x0C];
    unsigned int nPlayer;                       // 0x0C
};

extern int g_PlayerIndex;                       // 0x0000000141EBE5EC
extern char g_0000000141E29C80[672];            // 0x0000000141E29C80
extern int g_0000000141D68240;                  // 0x0000000141D68240
extern UI* g_0000000141EF6910;                  // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// 0x00000001400673E0
bool sub_00000001400673E0(Unit_1400673E0* pUnit)
{
    if (pUnit->nPlayer == g_PlayerIndex)
    {
        Player_1400673E0* pPlayer = reinterpret_cast<Player_1400673E0*>(g_0000000141E29C80) + pUnit->nPlayer;
        if (!pPlayer || !(pPlayer->nFlags & 2))
        {
            if (g_0000000141D68240)
                sub_000000014007F750(8);
            UI* pUI = g_0000000141EF6910;
            if (!pUI || pUI->bD8)
            {
                auto action = sub_00000001400649B0("latformDisconnect", 0xaf640d4c86023fcfull);
                auto target = sub_00000001400649B0("ystemMessage", 0xaf640e4c86024182ull);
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
                    auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
                    reinterpret_cast<Free>((*a)[4])(a, m.data);
                }
            }
        }
    }
    return true;
}
