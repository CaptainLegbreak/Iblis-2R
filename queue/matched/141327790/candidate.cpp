struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();   // 0x0000000141332DF0
extern IProvider* g_0000000141D21438;   // 0x0000000141D21438

// 0x0000000141327790
void* sub_0000000141327790(void* pThis, void* pOut)
{
    if (!g_0000000141D21438)
        protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();
    g_0000000141D21438->Get(pOut);
    return pOut;
}
