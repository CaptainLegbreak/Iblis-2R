// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_user_report_V4_2eproto();   // 0x0000000140D75AD0
extern InitNode g_0000000141EB09F0;   // 0x0000000141EB09F0
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140056620
void sub_0000000140056620()
{
    g_0000000141EB09F0.pfnInit = protobuf_AddDesc_user_report_V4_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EB09F0;
}
