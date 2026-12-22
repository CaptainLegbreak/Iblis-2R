struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fleaderboard_2eproto();   // 0x00000001413B7E30
extern IProvider* g_0000000141E105C0;   // 0x0000000141E105C0

// 0x00000001413B79B0
void* sub_00000001413B79B0(void* pThis, void* pOut)
{
    if (!g_0000000141E105C0)
        protobuf_AddDesc_rpc_external_2fv1_2fleaderboard_2eproto();
    g_0000000141E105C0->Get(pOut);
    return pOut;
}
