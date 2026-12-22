struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();   // 0x00000001413E5040
extern IProvider* g_0000000141E10820;   // 0x0000000141E10820

// 0x00000001413EF8E0
void* sub_00000001413EF8E0(void* pThis, void* pOut)
{
    if (!g_0000000141E10820)
        protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();
    g_0000000141E10820->Get(pOut);
    return pOut;
}
