// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_client_game_opened_2eproto();   // 0x00000001406AA4A0
extern InitNode g_0000000141D3A200;   // 0x0000000141D3A200
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C340
void sub_000000014003C340()
{
    g_0000000141D3A200.pfnInit = protobuf_AddDesc_client_game_opened_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D3A200;
}
