// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto();   // 0x00000001411D1F00
extern InitNode g_0000000141DCD930;   // 0x0000000141DCD930
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400591A0
void sub_00000001400591A0()
{
    g_0000000141DCD930.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fevent_view_types_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCD930;
}
