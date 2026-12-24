// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct IObject
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
extern IObject* SetLimitedTimeEventStatusRequest_default_instance_;   // 0x0000000141D21588
void protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();   // 0x0000000141355630

// 0x0000000141325690
void* sub_0000000141325690(void* pUnused, void* pOut)
{
    if (!SetLimitedTimeEventStatusRequest_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2flimited_time_event_2eproto();
    SetLimitedTimeEventStatusRequest_default_instance_->Get(pOut);
    return pOut;
}
