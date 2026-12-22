struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();   // 0x00000001413C1180
extern IProvider* g_0000000141E10658;   // 0x0000000141E10658

// 0x00000001413B5A70
void* sub_00000001413B5A70(void* pThis, void* pOut)
{
    if (!g_0000000141E10658)
        protobuf_AddDesc_rpc_external_2fv1_2fgeneric_resource_2eproto();
    g_0000000141E10658->Get(pOut);
    return pOut;
}
