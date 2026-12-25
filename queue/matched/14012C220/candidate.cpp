#include <atomic>
struct Unit
{
    char pad000[0x0C];
    int mode;                              // 0x0C
};
extern unsigned char g_0000000141C79061;   // 0x0000000141C79061
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
int sub_0000000140125140(int nSlot);   // 0x0000000140125140
struct Setting_0000000140093760;
Setting_0000000140093760* sub_000000014009A4B0();   // 0x000000014009A4B0
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the definition is written as returning nothing; this caller tests what it leaves in eax
struct Skill_14012C220
{
    char pad000[0x20];
    bool bAimed;                            // 0x20
    char pad021[0x78 - 0x21];
};
struct Registry_1400BD800
{
    char pad0000[0xD20];
    bool bReady;                            // 0xD20
    char pad0D21[0x1610 - 0xD21];
    Skill_14012C220* pTable;                    // 0x1610
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
extern bool g_0000000141D39C9A;   // 0x0000000141D39C9A
void sub_00000001400C3270(Registry_1400BD800* pRegistry, int nPlayer, int nSlot, void* pTarget);   // 0x00000001400C3270
inline bool IsAimed_14012C220(Registry_1400BD800* pRegistry, int nSkillId)
{
    if (nSkillId == -1 || (nSkillId >= 0x165 && nSkillId <= 0x16C) || nSkillId == 0x172)
        return false;
    return pRegistry->pTable[nSkillId].bAimed;
}

// Uses the skill in quick slot 4 at once when quick casting is on and it needs no aim.
// 0x000000014012C220
void sub_000000014012C220()
{
    if (g_0000000141C79061)
        return;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer || pPlayer->mode == 0x11)
        return;
    if (IsFeatureEnabled(3))
        return;
    int nSkillId = sub_0000000140125140(4);
    if (!sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_000000014009A4B0())))
        return;
    if (IsAimed_14012C220(sub_00000001400BD800(), nSkillId))
        return;
    if (*reinterpret_cast<std::atomic<bool>*>(&g_0000000141D39C9A))
        return;
    int nPlayer = g_PlayerIndex;
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    if (pRegistry->bReady)
        sub_00000001400C3270(pRegistry, nPlayer, 4, nullptr);
}
