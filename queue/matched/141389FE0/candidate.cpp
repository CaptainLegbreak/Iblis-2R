struct Deletable_00000001413878E0
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fweb_api_2eproto();   // 0x0000000141387930
extern Deletable_00000001413878E0* g_0000000141D217A8;   // 0x0000000141D217A8

// 0x0000000141389FE0
void* sub_0000000141389FE0(void* pThis, void* pOut)
{
    if (!g_0000000141D217A8)
        protobuf_AddDesc_rpc_external_2fv1_2fweb_api_2eproto();
    g_0000000141D217A8->Get(pOut);
    return pOut;
}
