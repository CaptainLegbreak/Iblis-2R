struct Deletable_0000000141416700
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fweb_api_2eproto();   // 0x0000000141416750
extern Deletable_0000000141416700* g_0000000141E109B8;   // 0x0000000141E109B8

// 0x0000000141418E00
void* sub_0000000141418E00(void* pThis, void* pOut)
{
    if (!g_0000000141E109B8)
        protobuf_AddDesc_rpc_external_2fv1_2fweb_api_2eproto();
    g_0000000141E109B8->Get(pOut);
    return pOut;
}
