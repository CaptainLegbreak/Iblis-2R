struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();   // 0x0000000141355630
extern IProvider* g_0000000141D21590;   // 0x0000000141D21590

// 0x00000001413256E0
void* sub_00000001413256E0(void* pThis, void* pOut)
{
    if (!g_0000000141D21590)
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();
    g_0000000141D21590->Get(pOut);
    return pOut;
}
