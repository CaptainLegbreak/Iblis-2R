struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();   // 0x00000001413E5040
extern IProvider* g_0000000141E107B0;   // 0x0000000141E107B0

// 0x00000001413EFB10
void* sub_00000001413EFB10(void* pThis, void* pOut)
{
    if (!g_0000000141E107B0)
        protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();
    g_0000000141E107B0->Get(pOut);
    return pOut;
}
