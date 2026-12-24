struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();   // 0x000000014136FC80
extern IProvider* g_0000000141D21688;   // 0x0000000141D21688

// 0x0000000141371940
void* sub_0000000141371940(void* pThis, void* pOut)
{
    if (!g_0000000141D21688)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();
    g_0000000141D21688->Get(pOut);
    return pOut;
}
