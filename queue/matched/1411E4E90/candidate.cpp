struct Message;
extern Message* SubscribeRequest_default_instance_;   // 0x0000000141E0FD08
extern void* g_00000001417D9FB0[];   // 0x00000001417D9FB0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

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
// 0x00000001411E4E90
void sub_00000001411E4E90(GeneratedMessage* __restrict pThis)
{
    pThis->pVtbl = (char*)g_00000001417D9FB0;
    if ((void*)pThis != (void*)SubscribeRequest_default_instance_)
    {
        delete pThis->pFirst;
        delete pThis->pSecond;
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
