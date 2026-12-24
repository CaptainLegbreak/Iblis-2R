struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2ffriend_info_2eproto();   // 0x0000000141362E60
extern IProvider* g_0000000141D21640;   // 0x0000000141D21640

// 0x0000000141364CA0
void* sub_0000000141364CA0(void* pThis, void* pOut)
{
    if (!g_0000000141D21640)
        protobuf_AddDesc_rpc_external_2fv1_2ffriend_info_2eproto();
    g_0000000141D21640->Get(pOut);
    return pOut;
}
