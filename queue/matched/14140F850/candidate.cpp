struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fnetwork_2eproto();   // 0x000000014140FBA0
extern IProvider* g_0000000141E10958;   // 0x0000000141E10958

// 0x000000014140F850
void* sub_000000014140F850(void* pThis, void* pOut)
{
    if (!g_0000000141E10958)
        protobuf_AddDesc_rpc_external_2fv1_2fnetwork_2eproto();
    g_0000000141E10958->Get(pOut);
    return pOut;
}
