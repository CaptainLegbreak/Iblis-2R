// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_item_moved_2eproto();   // 0x0000000140CEA240
extern InitNode g_0000000141DC15C0;   // 0x0000000141DC15C0
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x0000000140056340
void sub_0000000140056340()
{
    g_0000000141DC15C0.pfnInit = protobuf_AddDesc_item_moved_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC15C0;
}
