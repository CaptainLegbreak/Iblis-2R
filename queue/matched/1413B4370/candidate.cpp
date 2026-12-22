struct IProvider
{
    virtual void Slot0();
    virtual void Get(void* pOut);
};
void protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();   // 0x00000001413BE720
extern IProvider* TerrorZonesMessageRequest_default_instance_;   // 0x0000000141E10620

// 0x00000001413B4370
void* sub_00000001413B4370(void* pThis, void* pOut)
{
    if (!TerrorZonesMessageRequest_default_instance_)
        protobuf_AddDesc_rpc_external_2fv1_2fterror_zones_2eproto();
    TerrorZonesMessageRequest_default_instance_->Get(pOut);
    return pOut;
}
