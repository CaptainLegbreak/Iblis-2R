// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_item_socketed_2eproto();   // 0x0000000140CEC100
extern InitNode g_0000000141DC15E0;   // 0x0000000141DC15E0
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400563E0
void sub_00000001400563E0()
{
    g_0000000141DC15E0.pfnInit = protobuf_AddDesc_item_socketed_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC15E0;
}
