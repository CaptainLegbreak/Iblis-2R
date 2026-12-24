struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();   // 0x0000000141332DF0
extern IProvider* g_0000000141D21450;   // 0x0000000141D21450

// 0x00000001413276A0
void* sub_00000001413276A0(void* pThis, void* pOut)
{
    if (!g_0000000141D21450)
        protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();
    g_0000000141D21450->Get(pOut);
    return pOut;
}
