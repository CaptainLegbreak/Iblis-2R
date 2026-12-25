// Ported by tools/clone_port.py from the verified 0x0000000141326610 (sub_0000000141326610): the same code once relocations are masked.
struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();   // 0x0000000141343900
extern IProvider* GameMatchmakeResponse_default_instance_;   // 0x0000000141D21580

// 0x0000000141354C70
void* sub_0000000141354C70(void* pThis, void* pOut)
{
    if (!GameMatchmakeResponse_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();
    GameMatchmakeResponse_default_instance_->Get(pOut);
    return pOut;
}
