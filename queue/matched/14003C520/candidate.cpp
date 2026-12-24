// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_game_act_updated_2eproto();   // 0x00000001406B5FA0
extern InitNode g_0000000141D3A268;   // 0x0000000141D3A268
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C520
void sub_000000014003C520()
{
    g_0000000141D3A268.pfnInit = protobuf_AddDesc_game_act_updated_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D3A268;
}
