struct Deletable_00000001413838D0
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();   // 0x0000000141383990
extern Deletable_00000001413838D0* g_0000000141D21758;   // 0x0000000141D21758

// 0x000000014138A4A0
void* sub_000000014138A4A0(void* pThis, void* pOut)
{
    if (!g_0000000141D21758)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_proxy_2eproto();
    g_0000000141D21758->Get(pOut);
    return pOut;
}
