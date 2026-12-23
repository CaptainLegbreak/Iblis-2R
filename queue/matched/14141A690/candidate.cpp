struct Deletable_0000000141419300
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2figr_2eproto();   // 0x0000000141419340
extern Deletable_0000000141419300* g_0000000141E109C8;   // 0x0000000141E109C8

// 0x000000014141A690
void* sub_000000014141A690(void* pThis, void* pOut)
{
    if (!g_0000000141E109C8)
        protobuf_AddDesc_rpc_external_2fv1_2figr_2eproto();
    g_0000000141E109C8->Get(pOut);
    return pOut;
}
