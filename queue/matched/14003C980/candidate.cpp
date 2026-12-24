// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_common_game_context_2eproto();   // 0x00000001406CED70
extern InitNode g_0000000141D3A358;   // 0x0000000141D3A358
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C980
void sub_000000014003C980()
{
    g_0000000141D3A358.pfnInit = protobuf_AddDesc_common_game_context_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D3A358;
}
