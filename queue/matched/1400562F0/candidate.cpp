// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_item_dropped_2eproto();   // 0x0000000140CE92E0
extern InitNode g_0000000141DC15B0;   // 0x0000000141DC15B0
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400562F0
void sub_00000001400562F0()
{
    g_0000000141DC15B0.pfnInit = protobuf_AddDesc_item_dropped_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC15B0;
}
