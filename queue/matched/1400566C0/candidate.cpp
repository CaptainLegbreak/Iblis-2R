// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_performance_decrease_update_2eproto();   // 0x0000000140D7AF80
extern InitNode g_0000000141EB0A10;   // 0x0000000141EB0A10
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400566C0
void sub_00000001400566C0()
{
    g_0000000141EB0A10.pfnInit = protobuf_AddDesc_performance_decrease_update_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EB0A10;
}
