// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct IObject
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
extern IObject* SetLimitedTimeEventStatusRequest_default_instance_;   // 0x0000000141E10798
void protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();   // 0x00000001413E4050

// 0x00000001413B3A00
void* sub_00000001413B3A00(void* pUnused, void* pOut)
{
    if (!SetLimitedTimeEventStatusRequest_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();
    SetLimitedTimeEventStatusRequest_default_instance_->Get(pOut);
    return pOut;
}
