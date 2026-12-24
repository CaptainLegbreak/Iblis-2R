struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto();   // 0x0000000141364EA0
extern IProvider* g_0000000141D21650;   // 0x0000000141D21650

// 0x0000000141366010
void* sub_0000000141366010(void* pThis, void* pOut)
{
    if (!g_0000000141D21650)
        protobuf_AddDesc_rpc_external_2fv1_2fgem_ticket_2eproto();
    g_0000000141D21650->Get(pOut);
    return pOut;
}
