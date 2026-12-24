// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_user_report_V4_2eproto();   // 0x0000000140CF1800
extern InitNode g_0000000141DC1620;   // 0x0000000141DC1620
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140056520
void sub_0000000140056520()
{
    g_0000000141DC1620.pfnInit = protobuf_AddDesc_user_report_V4_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC1620;
}
