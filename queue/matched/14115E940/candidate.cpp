struct Message;
extern Message* GetPublicChannelTypesRequest_default_instance_;   // 0x0000000141D20AD8
extern const char g_00000001416EC308[];   // 0x00000001416EC308
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct SubMessage
{
    virtual ~SubMessage();
};
struct GeneratedMessage
{
    void* pVtbl;
    void* pMetadata;
    unsigned int nHasBits;
    SubMessage* pFirst;
    SubMessage* pSecond;
};

// A generated message's destructor: frees both sub-messages unless this is the default instance, then the metadata.
// 0x000000014115E940
void sub_000000014115E940(GeneratedMessage* __restrict pThis)
{
    pThis->pVtbl = (char*)g_00000001416EC308;
    if ((void*)pThis != (void*)GetPublicChannelTypesRequest_default_instance_)
    {
        delete pThis->pFirst;
        delete pThis->pSecond;
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
