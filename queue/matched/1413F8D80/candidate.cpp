struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fstats_2eproto();   // 0x0000000141420410
extern IProvider* g_0000000141E10A18;   // 0x0000000141E10A18

// 0x00000001413F8D80
void* sub_00000001413F8D80(void* pThis, void* pOut)
{
    if (!g_0000000141E10A18)
        protobuf_AddDesc_rpc_external_2fv1_2fstats_2eproto();
    g_0000000141E10A18->Get(pOut);
    return pOut;
}
