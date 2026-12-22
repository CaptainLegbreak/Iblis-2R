struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2ffriend_info_2eproto();   // 0x00000001413F1CA0
extern IProvider* g_0000000141E10848;   // 0x0000000141E10848

// 0x00000001413F3AE0
void* sub_00000001413F3AE0(void* pThis, void* pOut)
{
    if (!g_0000000141E10848)
        protobuf_AddDesc_rpc_external_2fv1_2ffriend_info_2eproto();
    g_0000000141E10848->Get(pOut);
    return pOut;
}
