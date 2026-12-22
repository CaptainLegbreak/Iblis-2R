struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();   // 0x00000001413FEA80
extern IProvider* g_0000000141E10898;   // 0x0000000141E10898

// 0x00000001414006F0
void* sub_00000001414006F0(void* pThis, void* pOut)
{
    if (!g_0000000141E10898)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_version_2eproto();
    g_0000000141E10898->Get(pOut);
    return pOut;
}
