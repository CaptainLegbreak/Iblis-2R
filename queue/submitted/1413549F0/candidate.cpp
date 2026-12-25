// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
extern IProvider* sub_0000000141D21550;   // 0x0000000141D21550
void protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();   // 0x0000000141343900

// 0x00000001413549F0
void* sub_00000001413549F0(void* pUnused, void* pOut)
{
    if (!sub_0000000141D21550)
        protobuf_AddDesc_rpc_external_2fv1_2fgame_management_2eproto();
    sub_0000000141D21550->Get(pOut);
    return pOut;
}
