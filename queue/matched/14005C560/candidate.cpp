// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_standard_2fattribution_2fpurchase_2eproto();   // 0x0000000141492DF0
extern InitNode g_0000000141DCF248;   // 0x0000000141DCF248
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C560
void sub_000000014005C560()
{
    g_0000000141DCF248.pfnInit = protobuf_AddDesc_standard_2fattribution_2fpurchase_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCF248;
}
