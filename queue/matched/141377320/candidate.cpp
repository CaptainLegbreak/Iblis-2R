struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();   // 0x0000000141377C90
extern IProvider* g_0000000141D216C8;   // 0x0000000141D216C8

// 0x0000000141377320
void* sub_0000000141377320(void* pThis, void* pOut)
{
    if (!g_0000000141D216C8)
        protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
    g_0000000141D216C8->Get(pOut);
    return pOut;
}
