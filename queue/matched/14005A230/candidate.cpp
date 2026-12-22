// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto();   // 0x00000001412BD610
extern InitNode g_0000000141EBD430;   // 0x0000000141EBD430
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005A230
void sub_000000014005A230()
{
    g_0000000141EBD430.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2fservice_options_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBD430;
}
