struct IMessage_141168A00
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416EC3A0[];   // 0x00000001416EC3A0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_141168A00
{
    const void* pVtbl;
    ~Base_141168A00() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_141168A00
{
    void* pData;            // 0x08
    ~Metadata_141168A00() { sub_0000000140A02FE0(this); }
};

struct Message_141168A00 : Base_141168A00
{
    Metadata_141168A00 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_141168A00* pFirst;        // 0x18
    IMessage_141168A00* pSecond;       // 0x20
    ~Message_141168A00();
};

extern Message_141168A00* const DeclineInvitationRequest_default_instance_;   // 0x0000000141D20AE0

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x0000000141168A00
void sub_0000000141168A00(Message_141168A00* pMessage)
{
    pMessage->~Message_141168A00();
}

inline Message_141168A00::~Message_141168A00()
{
    if (this == DeclineInvitationRequest_default_instance_)
        pVtbl = g_00000001416EC3A0;
    else
    {
        pVtbl = g_00000001416EC3A0;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
