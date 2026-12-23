struct Message;
extern Message* QueryRequest_default_instance_;   // 0x0000000141E0FF60
extern char g_00000001417E0978[];   // 0x00000001417E0978
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct SubMessage
{
    virtual ~SubMessage();
};
struct GeneratedMessage
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    SubMessage* pFirst;                     // 0x18
    char tString[0x18];                     // 0x20
    SubMessage* pSecond;                    // 0x38
};

// A generated message's destructor: frees both sub-messages unless this is the default instance, then the
// field at +0x20 and the metadata.
// 0x000000014121F9C0
void sub_000000014121F9C0(GeneratedMessage* __restrict pThis)
{
    pThis->pVtbl = g_00000001417E0978;
    if ((void*)pThis != (void*)QueryRequest_default_instance_)
    {
        delete pThis->pFirst;
        delete pThis->pSecond;
    }
    sub_0000000140724520((Array_140724520*)&pThis->tString);
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
