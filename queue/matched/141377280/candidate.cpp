struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();   // 0x0000000141377C90
extern IProvider* NewInviteRequest_default_instance_;   // 0x0000000141D21698

// 0x0000000141377280
void* sub_0000000141377280(void* pThis, void* pOut)
{
    if (!NewInviteRequest_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
    NewInviteRequest_default_instance_->Get(pOut);
    return pOut;
}
