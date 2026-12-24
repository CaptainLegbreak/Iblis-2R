// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto();   // 0x0000000141229590
extern InitNode g_0000000141DCDD20;   // 0x0000000141DCDD20
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059BF0
void sub_0000000140059BF0()
{
    g_0000000141DCDD20.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_listener_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCDD20;
}
