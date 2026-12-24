struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fdiablo_clone_2eproto();   // 0x000000014138C010
extern IProvider* g_0000000141D217D0;   // 0x0000000141D217D0

// 0x0000000141327EE0
void* sub_0000000141327EE0(void* pThis, void* pOut)
{
    if (!g_0000000141D217D0)
        protobuf_AddDesc_rpc_external_2fv1_2fdiablo_clone_2eproto();
    g_0000000141D217D0->Get(pOut);
    return pOut;
}
