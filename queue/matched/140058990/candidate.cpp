// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto();   // 0x00000001411FEF50
extern InitNode g_0000000141EBC8D0;   // 0x0000000141EBC8D0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058990
void sub_0000000140058990()
{
    g_0000000141EBC8D0.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fwhisper_listener_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC8D0;
}
