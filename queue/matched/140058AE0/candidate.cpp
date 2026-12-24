// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();   // 0x0000000141198B10
extern InitNode g_0000000141DCD5F0;   // 0x0000000141DCD5F0
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058AE0
void sub_0000000140058AE0()
{
    g_0000000141DCD5F0.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCD5F0;
}
