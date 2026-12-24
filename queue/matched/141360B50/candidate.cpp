struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();   // 0x0000000141356620
extern IProvider* g_0000000141D21600;   // 0x0000000141D21600

// 0x0000000141360B50
void* sub_0000000141360B50(void* pThis, void* pOut)
{
    if (!g_0000000141D21600)
        protobuf_AddDesc_rpc_external_2fv1_2fcharacter_2eproto();
    g_0000000141D21600->Get(pOut);
    return pOut;
}
