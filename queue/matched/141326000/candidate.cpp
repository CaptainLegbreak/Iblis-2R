struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();   // 0x0000000141330390
extern IProvider* TerrorZonesMessageRequest_default_instance_;   // 0x0000000141D21410

// 0x0000000141326000
void* sub_0000000141326000(void* pThis, void* pOut)
{
    if (!TerrorZonesMessageRequest_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
    TerrorZonesMessageRequest_default_instance_->Get(pOut);
    return pOut;
}
