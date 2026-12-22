struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();   // 0x00000001413E4050
extern IProvider* g_0000000141E107A0;   // 0x0000000141E107A0

// 0x00000001413B3A50
void* sub_00000001413B3A50(void* pThis, void* pOut)
{
    if (!g_0000000141E107A0)
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();
    g_0000000141E107A0->Get(pOut);
    return pOut;
}
