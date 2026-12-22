// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_common_user_data_2eproto();   // 0x0000000140748950
extern InitNode g_0000000141E29640;   // 0x0000000141E29640
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003CC10
void sub_000000014003CC10()
{
    g_0000000141E29640.pfnInit = protobuf_AddDesc_common_user_data_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29640;
}
