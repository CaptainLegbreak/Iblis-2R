struct Deletable_00000001414126F0
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();   // 0x00000001414127B0
extern Deletable_00000001414126F0* g_0000000141E10990;   // 0x0000000141E10990

// 0x00000001414192C0
void* sub_00000001414192C0(void* pThis, void* pOut)
{
    if (!g_0000000141E10990)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();
    g_0000000141E10990->Get(pOut);
    return pOut;
}
