// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();   // 0x0000000141238AC0
extern InitNode g_0000000141DCE058;   // 0x0000000141DCE058
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005A130
void sub_000000014005A130()
{
    g_0000000141DCE058.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE058;
}
