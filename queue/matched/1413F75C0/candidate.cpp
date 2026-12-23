struct Deletable_00000001413F4F50
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fhttp_proxy_2eproto();   // 0x00000001413F4FA0
extern Deletable_00000001413F4F50* g_0000000141E10878;   // 0x0000000141E10878

// 0x00000001413F75C0
void* sub_00000001413F75C0(void* pThis, void* pOut)
{
    if (!g_0000000141E10878)
        protobuf_AddDesc_rpc_external_2fv1_2fhttp_proxy_2eproto();
    g_0000000141E10878->Get(pOut);
    return pOut;
}
