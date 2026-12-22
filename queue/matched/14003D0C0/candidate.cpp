// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_common_attacker_state_2eproto();   // 0x000000014075D930
extern InitNode g_0000000141E29738;   // 0x0000000141E29738
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014003D0C0
void sub_000000014003D0C0()
{
    g_0000000141E29738.pfnInit = protobuf_AddDesc_common_attacker_state_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141E29738;
}
