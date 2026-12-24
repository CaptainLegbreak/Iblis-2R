struct Deletable_000000014138A4E0
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2figr_2eproto();   // 0x000000014138A520
extern Deletable_000000014138A4E0* g_0000000141D217B0;   // 0x0000000141D217B0

// 0x000000014138B8C0
void* sub_000000014138B8C0(void* pThis, void* pOut)
{
    if (!g_0000000141D217B0)
        protobuf_AddDesc_rpc_external_2fv1_2figr_2eproto();
    g_0000000141D217B0->Get(pOut);
    return pOut;
}
