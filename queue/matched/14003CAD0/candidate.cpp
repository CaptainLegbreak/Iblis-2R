// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_frontend_character_converted_2eproto();   // 0x0000000140742990
extern InitNode g_0000000141E295F8;   // 0x0000000141E295F8
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003CAD0
void sub_000000014003CAD0()
{
    g_0000000141E295F8.pfnInit = protobuf_AddDesc_frontend_character_converted_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E295F8;
}
