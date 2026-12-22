// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto();   // 0x00000001412B2FE0
extern InitNode g_0000000141EBD280;   // 0x0000000141EBD280
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140059F40
void sub_0000000140059F40()
{
    g_0000000141EBD280.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2frole_types_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD280;
}
