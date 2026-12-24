struct Message;
extern Message* UnsubscribeRequest_default_instance_;   // 0x0000000141D20AD0
extern char g_00000001416ECB88[];   // 0x00000001416ECB88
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
// 0x0000000141161210
void sub_0000000141161210(GeneratedMessage* __restrict pThis)
{
    pThis->pVtbl = g_00000001416ECB88;
    if ((void*)pThis != (void*)UnsubscribeRequest_default_instance_)
    {
        delete pThis->pFirst;
        delete pThis->pSecond;
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
