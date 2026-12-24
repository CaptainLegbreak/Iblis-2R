// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto();   // 0x000000014121F9A0
extern InitNode g_0000000141DCDC08;   // 0x0000000141DCDC08
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059970
void sub_0000000140059970()
{
    g_0000000141DCDC08.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2finvitation_types_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCDC08;
}
