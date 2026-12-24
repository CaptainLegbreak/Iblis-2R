// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_telemetry_2fnetwork_latency_2eproto();   // 0x00000001413A1220
extern InitNode g_0000000141DCE608;   // 0x0000000141DCE608
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005B6B0
void sub_000000014005B6B0()
{
    g_0000000141DCE608.pfnInit = protobuf_AddDesc_telemetry_2fnetwork_latency_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DCE608;
}
