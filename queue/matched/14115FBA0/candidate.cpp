struct Message;
extern Message* FindChannelRequest_default_instance_;   // 0x0000000141D20B20
extern const char g_00000001416EBEE0[];   // 0x00000001416EBEE0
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
// 0x000000014115FBA0
void sub_000000014115FBA0(GeneratedMessage* __restrict pThis)
{
    pThis->pVtbl = (char*)g_00000001416EBEE0;
    if ((void*)pThis != (void*)FindChannelRequest_default_instance_)
    {
        delete pThis->pFirst;
        delete pThis->pSecond;
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
