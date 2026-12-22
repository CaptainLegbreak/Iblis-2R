// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_frontend_character_deleted_2eproto();   // 0x0000000140741660
extern InitNode g_0000000141E295E8;   // 0x0000000141E295E8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003CA80
void sub_000000014003CA80()
{
    g_0000000141E295E8.pfnInit = protobuf_AddDesc_frontend_character_deleted_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E295E8;
}
