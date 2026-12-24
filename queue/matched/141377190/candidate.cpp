struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();   // 0x0000000141377C90
extern IProvider* g_0000000141D21708;   // 0x0000000141D21708

// 0x0000000141377190
void* sub_0000000141377190(void* pThis, void* pOut)
{
    if (!g_0000000141D21708)
        protobuf_AddDesc_rpc_external_2fv1_2flobby_2eproto();
    g_0000000141D21708->Get(pOut);
    return pOut;
}
