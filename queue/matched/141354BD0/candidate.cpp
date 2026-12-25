// Ported by tools/clone_port.py from the verified 0x0000000141326610 (sub_0000000141326610): the same code once relocations are masked.
struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();   // 0x0000000141343900
extern IProvider* g_0000000141D21518;   // 0x0000000141D21518

// 0x0000000141354BD0
void* sub_0000000141354BD0(void* pThis, void* pOut)
{
    if (!g_0000000141D21518)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();
    g_0000000141D21518->Get(pOut);
    return pOut;
}
