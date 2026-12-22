struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();   // 0x0000000141406AB0
extern IProvider* g_0000000141E10900;   // 0x0000000141E10900

// 0x0000000141405F00
void* sub_0000000141405F00(void* pThis, void* pOut)
{
    if (!g_0000000141E10900)
        protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
    g_0000000141E10900->Get(pOut);
    return pOut;
}
