struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fleaderboard_2eproto();   // 0x0000000141329AA0
extern IProvider* g_0000000141D213D8;   // 0x0000000141D213D8

// 0x00000001413295D0
void* sub_00000001413295D0(void* pThis, void* pOut)
{
    if (!g_0000000141D213D8)
        protobuf_AddDesc_rpc_external_2fv1_2fleaderboard_2eproto();
    g_0000000141D213D8->Get(pOut);
    return pOut;
}
