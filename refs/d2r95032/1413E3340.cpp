struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();   // 0x00000001413D20D0
extern IProvider* g_0000000141E10768;   // 0x0000000141E10768

// 0x00000001413E3340
void* sub_00000001413E3340(void* pThis, void* pOut)
{
    if (!g_0000000141E10768)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();
    g_0000000141E10768->Get(pOut);
    return pOut;
}
