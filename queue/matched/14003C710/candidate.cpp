// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_game_boss_killed_2eproto();   // 0x000000014072CFD0
extern InitNode g_0000000141E29530;   // 0x0000000141E29530
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C710
void sub_000000014003C710()
{
    g_0000000141E29530.pfnInit = protobuf_AddDesc_game_boss_killed_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29530;
}
