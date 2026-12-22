// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_rpc_local_2fheader_2eproto();   // 0x0000000141424650
extern InitNode g_0000000141EBD820;   // 0x0000000141EBD820
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B2D0
void sub_000000014005B2D0()
{
    g_0000000141EBD820.pfnInit = protobuf_AddDesc_rpc_local_2fheader_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD820;
}
