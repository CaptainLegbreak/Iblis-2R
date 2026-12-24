// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_item_sold_2eproto();   // 0x00000001406CC720
extern InitNode g_0000000141D3A338;   // 0x0000000141D3A338
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C8E0
void sub_000000014003C8E0()
{
    g_0000000141D3A338.pfnInit = protobuf_AddDesc_item_sold_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D3A338;
}
