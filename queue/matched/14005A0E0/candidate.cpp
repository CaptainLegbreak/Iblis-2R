// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto();   // 0x0000000141234E20
extern InitNode g_0000000141DCE048;   // 0x0000000141DCE048
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005A0E0
void sub_000000014005A0E0()
{
    g_0000000141DCE048.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fserver_2fv2_2fchannel_types_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE048;
}
