// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_game_quest_update_2eproto();   // 0x00000001406B2690
extern InitNode g_0000000141D3A258;   // 0x0000000141D3A258
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C4D0
void sub_000000014003C4D0()
{
    g_0000000141D3A258.pfnInit = protobuf_AddDesc_game_quest_update_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D3A258;
}
