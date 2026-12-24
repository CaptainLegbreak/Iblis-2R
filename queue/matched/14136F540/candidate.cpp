struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();   // 0x0000000141336E40
extern IProvider* AuthSessionResponse_default_instance_;   // 0x0000000141D214A0

// 0x000000014136F540
void* sub_000000014136F540(void* pThis, void* pOut)
{
    if (!AuthSessionResponse_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2fd2r_connection_2eproto();
    AuthSessionResponse_default_instance_->Get(pOut);
    return pOut;
}
