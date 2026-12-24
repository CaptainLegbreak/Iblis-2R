struct Deletable_00000001413957F0
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_local_2fheader_2eproto();   // 0x0000000141395830
extern Deletable_00000001413957F0* g_0000000141D21840;   // 0x0000000141D21840

// 0x0000000141397530
void* sub_0000000141397530(void* pThis, void* pOut)
{
    if (!g_0000000141D21840)
        protobuf_AddDesc_rpc_local_2fheader_2eproto();
    g_0000000141D21840->Get(pOut);
    return pOut;
}
