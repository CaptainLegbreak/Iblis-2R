struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();   // 0x0000000141356620
extern IProvider* g_0000000141D215B8;   // 0x0000000141D215B8

// 0x00000001413608D0
void* sub_00000001413608D0(void* pThis, void* pOut)
{
    if (!g_0000000141D215B8)
        protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();
    g_0000000141D215B8->Get(pOut);
    return pOut;
}
