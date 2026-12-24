struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fcharlist_2eproto();   // 0x000000014138F740
extern IProvider* g_0000000141D217F8;   // 0x0000000141D217F8

// 0x00000001413693B0
void* sub_00000001413693B0(void* pThis, void* pOut)
{
    if (!g_0000000141D217F8)
        protobuf_AddDesc_rpc_external_2fv1_2fcharlist_2eproto();
    g_0000000141D217F8->Get(pOut);
    return pOut;
}
