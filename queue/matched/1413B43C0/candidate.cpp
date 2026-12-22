struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x00000001413BCB00
extern IProvider* g_0000000141E10608;   // 0x0000000141E10608

// 0x00000001413B43C0
void* sub_00000001413B43C0(void* pThis, void* pOut)
{
    if (!g_0000000141E10608)
        protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141E10608->Get(pOut);
    return pOut;
}
