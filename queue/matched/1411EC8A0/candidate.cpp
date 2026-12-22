struct IMessage_1411EC8A0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417D9C08[];   // 0x00000001417D9C08
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_1411EC8A0
{
    const void* pVtbl;
    ~Base_1411EC8A0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1411EC8A0
{
    void* pData;            // 0x08
    ~Metadata_1411EC8A0() { sub_0000000140A7CCF0(this); }
};

struct Message_1411EC8A0 : Base_1411EC8A0
{
    Metadata_1411EC8A0 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_1411EC8A0* pFirst;        // 0x18
    IMessage_1411EC8A0* pSecond;       // 0x20
    ~Message_1411EC8A0();
};

extern Message_1411EC8A0* const AcceptInvitationRequest_default_instance_;   // 0x0000000141E0FD38

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x00000001411EC8A0
void sub_00000001411EC8A0(Message_1411EC8A0* pMessage)
{
    pMessage->~Message_1411EC8A0();
}

inline Message_1411EC8A0::~Message_1411EC8A0()
{
    if (this == AcceptInvitationRequest_default_instance_)
        pVtbl = g_00000001417D9C08;
    else
    {
        pVtbl = g_00000001417D9C08;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
