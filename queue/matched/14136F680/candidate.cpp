struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();   // 0x0000000141336E40
extern IProvider* g_0000000141D214F0;   // 0x0000000141D214F0

// 0x000000014136F680
void* sub_000000014136F680(void* pThis, void* pOut)
{
    if (!g_0000000141D214F0)
        protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
    g_0000000141D214F0->Get(pOut);
    return pOut;
}
