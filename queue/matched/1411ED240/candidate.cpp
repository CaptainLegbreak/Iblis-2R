struct IMessage_1411ED240
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417D9A28[];   // 0x00000001417D9A28
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_1411ED240
{
    const void* pVtbl;
    ~Base_1411ED240() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1411ED240
{
    void* pData;            // 0x08
    ~Metadata_1411ED240() { sub_0000000140A7CCF0(this); }
};

struct Message_1411ED240 : Base_1411ED240
{
    Metadata_1411ED240 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_1411ED240* pFirst;        // 0x18
    IMessage_1411ED240* pSecond;       // 0x20
    ~Message_1411ED240();
};

extern Message_1411ED240* const DeclineInvitationRequest_default_instance_;   // 0x0000000141E0FDA8

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x00000001411ED240
void sub_00000001411ED240(Message_1411ED240* pMessage)
{
    pMessage->~Message_1411ED240();
}

inline Message_1411ED240::~Message_1411ED240()
{
    if (this == DeclineInvitationRequest_default_instance_)
        pVtbl = g_00000001417D9A28;
    else
    {
        pVtbl = g_00000001417D9A28;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
