// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto();   // 0x0000000141208C40
extern InitNode g_0000000141EBC900;   // 0x0000000141EBC900
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058A80
void sub_0000000140058A80()
{
    g_0000000141EBC900.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fsemantic_version_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC900;
}
