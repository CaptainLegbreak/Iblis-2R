// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_game_quest_reward_update_2eproto();   // 0x0000000140CF4460
extern InitNode g_0000000141DC1630;   // 0x0000000141DC1630
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140056570
void sub_0000000140056570()
{
    g_0000000141DC1630.pfnInit = protobuf_AddDesc_game_quest_reward_update_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC1630;
}
