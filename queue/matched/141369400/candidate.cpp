struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fcharlist_2eproto();   // 0x000000014138F740
extern IProvider* g_0000000141D217F0;   // 0x0000000141D217F0

// 0x0000000141369400
void* sub_0000000141369400(void* pThis, void* pOut)
{
    if (!g_0000000141D217F0)
        protobuf_AddDesc_rpc_external_2fv1_2fcharlist_2eproto();
    g_0000000141D217F0->Get(pOut);
    return pOut;
}
