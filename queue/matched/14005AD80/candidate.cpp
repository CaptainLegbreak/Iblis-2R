// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_rpc_external_2fv1_2ffriend_info_2eproto();   // 0x00000001413F1CA0
extern InitNode g_0000000141EBD700;   // 0x0000000141EBD700
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005AD80
void sub_000000014005AD80()
{
    g_0000000141EBD700.pfnInit = protobuf_AddDesc_rpc_external_2fv1_2ffriend_info_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD700;
}
