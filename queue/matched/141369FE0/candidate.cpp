struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fstats_2eproto();   // 0x00000001413915F0
extern IProvider* g_0000000141D21810;   // 0x0000000141D21810

// 0x0000000141369FE0
void* sub_0000000141369FE0(void* pThis, void* pOut)
{
    if (!g_0000000141D21810)
        protobuf_AddDesc_rpc_external_2fv1_2fstats_2eproto();
    g_0000000141D21810->Get(pOut);
    return pOut;
}
