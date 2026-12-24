// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_item_picked_up_2eproto();   // 0x0000000140CE7300
extern InitNode g_0000000141DC1590;   // 0x0000000141DC1590
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140056250
void sub_0000000140056250()
{
    g_0000000141DC1590.pfnInit = protobuf_AddDesc_item_picked_up_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC1590;
}
