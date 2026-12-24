// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_frontend_character_deleted_2eproto();   // 0x00000001406D1960
extern InitNode g_0000000141D3A368;   // 0x0000000141D3A368
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003C9D0
void sub_000000014003C9D0()
{
    g_0000000141D3A368.pfnInit = protobuf_AddDesc_frontend_character_deleted_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141D3A368;
}
