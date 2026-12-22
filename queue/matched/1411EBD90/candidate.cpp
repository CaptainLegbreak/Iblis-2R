struct IMessage_1411EBD90
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417D9E80[];   // 0x00000001417D9E80
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_1411EBD90
{
    const void* pVtbl;
    ~Base_1411EBD90() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1411EBD90
{
    void* pData;            // 0x08
    ~Metadata_1411EBD90() { sub_0000000140A7CCF0(this); }
};

struct Message_1411EBD90 : Base_1411EBD90
{
    Metadata_1411EBD90 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_1411EBD90* pFirst;        // 0x18
    IMessage_1411EBD90* pSecond;       // 0x20
    ~Message_1411EBD90();
};

extern Message_1411EBD90* const SendInvitationRequest_default_instance_;   // 0x0000000141E0FD80

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x00000001411EBD90
void sub_00000001411EBD90(Message_1411EBD90* pMessage)
{
    pMessage->~Message_1411EBD90();
}

inline Message_1411EBD90::~Message_1411EBD90()
{
    if (this == SendInvitationRequest_default_instance_)
        pVtbl = g_00000001417D9E80;
    else
    {
        pVtbl = g_00000001417D9E80;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
