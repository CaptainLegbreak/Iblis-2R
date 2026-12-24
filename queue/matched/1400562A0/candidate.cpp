// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_frontend_character_created_2eproto();   // 0x0000000140CE8260
extern InitNode g_0000000141DC15A0;   // 0x0000000141DC15A0
extern InitNode* g_0000000141CFBD60;   // 0x0000000141CFBD60

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x00000001400562A0
void sub_00000001400562A0()
{
    g_0000000141DC15A0.pfnInit = protobuf_AddDesc_frontend_character_created_2eproto;
    InitNode** ppLink = &g_0000000141CFBD60;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141DC15A0;
}
