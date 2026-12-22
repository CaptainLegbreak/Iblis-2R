// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct InitNode
{
    void (*pfnInit)();
    InitNode* pNext;
};
void protobuf_AddDesc_standard_2fnetwork_2fudp_quality_sample_2eproto();   // 0x00000001415285B0
extern InitNode g_0000000141EBE558;   // 0x0000000141EBE558
extern InitNode* g_0000000141DEAF88;   // 0x0000000141DEAF88

// Dynamic initializer of a static list node: sets its callback and appends it to the global list.
// 0x000000014005C5E0
void sub_000000014005C5E0()
{
    g_0000000141EBE558.pfnInit = protobuf_AddDesc_standard_2fnetwork_2fudp_quality_sample_2eproto;
    InitNode** ppLink = &g_0000000141DEAF88;
    while (*ppLink)
        ppLink = &(*ppLink)->pNext;
    *ppLink = &g_0000000141EBE558;
}
