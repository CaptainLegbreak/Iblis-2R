struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();   // 0x00000001413C5290
extern IProvider* SessionUpdateRequest_default_instance_;   // 0x0000000141E10678

// 0x00000001413FE390
void* sub_00000001413FE390(void* pThis, void* pOut)
{
    if (!SessionUpdateRequest_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
    SessionUpdateRequest_default_instance_->Get(pOut);
    return pOut;
}
