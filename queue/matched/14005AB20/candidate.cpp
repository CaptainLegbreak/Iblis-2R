// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_rpc_external_2fv1_2fleaderboard_2eproto();   // 0x0000000141329AA0
extern InitNode g_0000000141DCE390;   // 0x0000000141DCE390
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005AB20
void sub_000000014005AB20()
{
    g_0000000141DCE390.pfnInit = protobuf_AddDesc_rpc_external_2fv1_2fleaderboard_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE390;
}
