struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fheader_2eproto();   // 0x000000014132E770
extern IProvider* g_0000000141D21400;   // 0x0000000141D21400

// 0x0000000141326050
void* sub_0000000141326050(void* pThis, void* pOut)
{
    if (!g_0000000141D21400)
        protobuf_AddDesc_rpc_external_2fheader_2eproto();
    g_0000000141D21400->Get(pOut);
    return pOut;
}
