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
struct Skill_14012BC90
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
    Skill_14012BC90* pTable;                    // 0x1610
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800
extern bool g_0000000141D39C9A;   // 0x0000000141D39C9A
void sub_00000001400C3270(Registry_1400BD800* pRegistry, int nPlayer, int nSlot, bool bHeld);   // 0x00000001400C3270
// iblis: differs the last argument is a flag here (movzx r9d, sil)
inline bool IsAimed_14012BC90(Registry_1400BD800* pRegistry, int nSkillId)
{
    if (nSkillId == -1 || (nSkillId >= 0x165 && nSkillId <= 0x16C) || nSkillId == 0x172)
        return false;
    return pRegistry->pTable[nSkillId].bAimed;
}

struct Settings_077F30
{
    char pad00[0x5C];
    bool bOneRow;                           // 0x5C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
void sub_0000000140125390(int nIndex, int nArg);   // 0x0000000140125390
inline bool IsBlocked_14012BC90(int nSlot)
{
    return nSlot > 8 && g_0000000141D22448 && g_0000000141D22448->bOneRow == 1;
}

// Uses the skill in a quick slot at once when quick casting is on and it needs no aim, else picks it.
// 0x000000014012BC90
void sub_000000014012BC90(int nSlot, bool bHeld)
{
    if (g_0000000141C79061)
        return;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer || pPlayer->mode == 0x11)
        return;
    if (IsBlocked_14012BC90(nSlot))
        return;
    if (IsFeatureEnabled(3))
        return;
    int nSkillId = sub_0000000140125140(nSlot);
    if (sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_000000014009A4B0())) && !IsAimed_14012BC90(sub_00000001400BD800(), nSkillId))
    {
        if (*reinterpret_cast<std::atomic<bool>*>(&g_0000000141D39C9A))
            return;
        int nPlayer = g_PlayerIndex;
        Registry_1400BD800* pRegistry = sub_00000001400BD800();
        if (pRegistry->bReady && nSlot != -1)
            sub_00000001400C3270(pRegistry, nPlayer, nSlot, bHeld);
    }
    else if (bHeld)
        sub_0000000140125390(nSlot, 0);
}
