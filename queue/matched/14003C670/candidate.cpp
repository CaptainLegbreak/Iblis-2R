// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_game_ended_2eproto();   // 0x00000001407299F0
extern InitNode g_0000000141E29508;   // 0x0000000141E29508
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C670
void sub_000000014003C670()
{
    g_0000000141E29508.pfnInit = protobuf_AddDesc_game_ended_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29508;
}
