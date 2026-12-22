struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();   // 0x00000001413C1180
extern IProvider* g_0000000141E10648;   // 0x0000000141E10648

// 0x00000001413B5A20
void* sub_00000001413B5A20(void* pThis, void* pOut)
{
    if (!g_0000000141E10648)
        protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();
    g_0000000141E10648->Get(pOut);
    return pOut;
}
