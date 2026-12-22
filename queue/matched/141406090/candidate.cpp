struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();   // 0x0000000141406AB0
extern IProvider* NewInviteRequest_default_instance_;   // 0x0000000141E108A8

// 0x0000000141406090
void* sub_0000000141406090(void* pThis, void* pOut)
{
    if (!NewInviteRequest_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
    NewInviteRequest_default_instance_->Get(pOut);
    return pOut;
}
