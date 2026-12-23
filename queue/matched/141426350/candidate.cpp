struct Deletable_0000000141424610
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_local_2fheader_2eproto();   // 0x0000000141424650
extern Deletable_0000000141424610* g_0000000141E10A50;   // 0x0000000141E10A50

// 0x0000000141426350
void* sub_0000000141426350(void* pThis, void* pOut)
{
    if (!g_0000000141E10A50)
        protobuf_AddDesc_rpc_local_2fheader_2eproto();
    g_0000000141E10A50->Get(pOut);
    return pOut;
}
