struct Deletable_0000000141366170
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fhttp_proxy_2eproto();   // 0x00000001413661C0
extern Deletable_0000000141366170* g_0000000141D21660;   // 0x0000000141D21660

// 0x00000001413687D0
void* sub_00000001413687D0(void* pThis, void* pOut)
{
    if (!g_0000000141D21660)
        protobuf_AddDesc_rpc_external_2fv1_2fhttp_proxy_2eproto();
    g_0000000141D21660->Get(pOut);
    return pOut;
}
