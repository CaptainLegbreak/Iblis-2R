// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_game_player_activity_changed_2eproto();   // 0x0000000140CE55F0
extern InitNode g_0000000141DC1580;   // 0x0000000141DC1580
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140056200
void sub_0000000140056200()
{
    g_0000000141DC1580.pfnInit = protobuf_AddDesc_game_player_activity_changed_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC1580;
}
