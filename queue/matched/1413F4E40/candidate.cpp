struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto();   // 0x00000001413F3CE0
extern IProvider* g_0000000141E10860;   // 0x0000000141E10860

// 0x00000001413F4E40
void* sub_00000001413F4E40(void* pThis, void* pOut)
{
    if (!g_0000000141E10860)
        protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto();
    g_0000000141E10860->Get(pOut);
    return pOut;
}
