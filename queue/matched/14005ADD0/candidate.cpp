// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto();   // 0x00000001413F3CE0
extern InitNode g_0000000141EBD710;   // 0x0000000141EBD710
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005ADD0
void sub_000000014005ADD0()
{
    g_0000000141EBD710.pfnInit = protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD710;
}
