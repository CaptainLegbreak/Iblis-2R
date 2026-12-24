struct IMessage_1411691A0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416EC7E0[];   // 0x00000001416EC7E0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_1411691A0
{
    const void* pVtbl;
    ~Base_1411691A0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_1411691A0
{
    void* pData;            // 0x08
    ~Metadata_1411691A0() { sub_0000000140A02FE0(this); }
};

struct Message_1411691A0 : Base_1411691A0
{
    Metadata_1411691A0 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_1411691A0* pFirst;        // 0x18
    IMessage_1411691A0* pSecond;       // 0x20
    ~Message_1411691A0();
};

extern Message_1411691A0* const RevokeInvitationRequest_default_instance_;   // 0x0000000141D20B70

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x00000001411691A0
void sub_00000001411691A0(Message_1411691A0* pMessage)
{
    pMessage->~Message_1411691A0();
}

inline Message_1411691A0::~Message_1411691A0()
{
    if (this == RevokeInvitationRequest_default_instance_)
        pVtbl = g_00000001416EC7E0;
    else
    {
        pVtbl = g_00000001416EC7E0;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
