// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_telemetry_2fnetwork_trace_2eproto();   // 0x00000001413A3140
extern InitNode g_0000000141DCE618;   // 0x0000000141DCE618
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B700
void sub_000000014005B700()
{
    g_0000000141DCE618.pfnInit = protobuf_AddDesc_telemetry_2fnetwork_trace_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE618;
}
