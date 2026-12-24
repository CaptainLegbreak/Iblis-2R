// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto();   // 0x000000014138D850
extern InitNode g_0000000141DCE508;   // 0x0000000141DCE508
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B200
void sub_000000014005B200()
{
    g_0000000141DCE508.pfnInit = protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_common_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE508;
}
