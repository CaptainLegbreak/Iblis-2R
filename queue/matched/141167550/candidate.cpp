struct IMessage_141167550
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416ECAF0[];   // 0x00000001416ECAF0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_141167550
{
    const void* pVtbl;
    ~Base_141167550() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_141167550
{
    void* pData;            // 0x08
    ~Metadata_141167550() { sub_0000000140A02FE0(this); }
};

struct Message_141167550 : Base_141167550
{
    Metadata_141167550 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_141167550* pFirst;        // 0x18
    IMessage_141167550* pSecond;       // 0x20
    ~Message_141167550();
};

extern Message_141167550* const SendInvitationRequest_default_instance_;   // 0x0000000141D20B38

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x0000000141167550
void sub_0000000141167550(Message_141167550* pMessage)
{
    pMessage->~Message_141167550();
}

inline Message_141167550::~Message_141167550()
{
    if (this == SendInvitationRequest_default_instance_)
        pVtbl = g_00000001416ECAF0;
    else
    {
        pVtbl = g_00000001416ECAF0;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
