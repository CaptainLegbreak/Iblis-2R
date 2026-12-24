struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fnetwork_2eproto();   // 0x0000000141380D80
extern IProvider* g_0000000141D21750;   // 0x0000000141D21750

// 0x0000000141380A80
void* sub_0000000141380A80(void* pThis, void* pOut)
{
    if (!g_0000000141D21750)
        protobuf_AddDesc_rpc_external_2fv1_2fnetwork_2eproto();
    g_0000000141D21750->Get(pOut);
    return pOut;
}
