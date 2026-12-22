// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_standard_2fprocess_2ffinish_2eproto();   // 0x000000014151F740
extern InitNode g_0000000141EBE508;   // 0x0000000141EBE508
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C450
void sub_000000014005C450()
{
    g_0000000141EBE508.pfnInit = protobuf_AddDesc_standard_2fprocess_2ffinish_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBE508;
}
