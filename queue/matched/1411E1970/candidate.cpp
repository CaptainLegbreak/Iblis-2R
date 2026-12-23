struct Message;
extern Message* DissolveChannelRequest_default_instance_;   // 0x0000000141E0FD68
extern char g_00000001417DA340[];   // 0x00000001417DA340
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
// 0x00000001411E1970
void sub_00000001411E1970(GeneratedMessage* __restrict pThis)
{
    pThis->pVtbl = g_00000001417DA340;
    if ((void*)pThis != (void*)DissolveChannelRequest_default_instance_)
    {
        delete pThis->pFirst;
        delete pThis->pSecond;
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
