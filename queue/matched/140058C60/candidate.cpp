// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto();   // 0x0000000141223A30
extern InitNode g_0000000141EBC9F8;   // 0x0000000141EBC9F8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058C60
void sub_0000000140058C60()
{
    g_0000000141EBC9F8.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fresource_service_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC9F8;
}
