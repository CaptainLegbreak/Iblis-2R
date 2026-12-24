struct Message;
extern Message* QueryRequest_default_instance_;   // 0x0000000141D20D58
extern char g_00000001416F3298[];   // 0x00000001416F3298
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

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
// 0x000000014119B150
void sub_000000014119B150(GeneratedMessage* __restrict pThis)
{
    pThis->pVtbl = g_00000001416F3298;
    if ((void*)pThis != (void*)QueryRequest_default_instance_)
    {
        delete pThis->pFirst;
        delete pThis->pSecond;
    }
    sub_00000001406B4820((Array_1406B4820*)&pThis->tString);
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
