// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();   // 0x00000001414127B0
extern InitNode g_0000000141EBD788;   // 0x0000000141EBD788
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B000
void sub_000000014005B000()
{
    g_0000000141EBD788.pfnInit = protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD788;
}
