// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto();   // 0x000000014121D380
extern InitNode g_0000000141EBC9C0;   // 0x0000000141EBC9C0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058BE0
void sub_0000000140058BE0()
{
    g_0000000141EBC9C0.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fpresence_service_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC9C0;
}
