// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_standard_2fnetwork_2fudp_quality_sample_2eproto();   // 0x0000000141499F70
extern InitNode g_0000000141DCF280;   // 0x0000000141DCF280
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C650
void sub_000000014005C650()
{
    g_0000000141DCF280.pfnInit = protobuf_AddDesc_standard_2fnetwork_2fudp_quality_sample_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCF280;
}
