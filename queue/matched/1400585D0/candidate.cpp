// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto();   // 0x0000000141197300
extern InitNode g_0000000141EBC810;   // 0x0000000141EBC810
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400585D0
void sub_00000001400585D0()
{
    g_0000000141EBC810.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fattribute_types_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBC810;
}
