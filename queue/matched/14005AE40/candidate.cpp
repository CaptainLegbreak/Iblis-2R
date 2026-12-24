// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto();   // 0x0000000141364EA0
extern InitNode g_0000000141DCE438;   // 0x0000000141DCE438
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005AE40
void sub_000000014005AE40()
{
    g_0000000141DCE438.pfnInit = protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE438;
}
