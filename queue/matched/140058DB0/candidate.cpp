// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto();   // 0x000000014122BF30
extern InitNode g_0000000141EBCA78;   // 0x0000000141EBCA78
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140058DB0
void sub_0000000140058DB0()
{
    g_0000000141EBCA78.pfnInit = protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fapi_2fclient_2fv1_2fblock_list_service_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBCA78;
}
