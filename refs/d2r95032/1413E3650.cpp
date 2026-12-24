struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();   // 0x00000001413D20D0
extern IProvider* GameMatchmakeResponse_default_instance_;   // 0x0000000141E10708

// 0x00000001413E3650
void* sub_00000001413E3650(void* pThis, void* pOut)
{
    if (!GameMatchmakeResponse_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();
    GameMatchmakeResponse_default_instance_->Get(pOut);
    return pOut;
}
