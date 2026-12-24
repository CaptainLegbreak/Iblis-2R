// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto();   // 0x0000000141145290
extern InitNode g_0000000141DCD4B0;   // 0x0000000141DCD4B0
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058700
void sub_0000000140058700()
{
    g_0000000141DCD4B0.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fauthentication_service_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCD4B0;
}
