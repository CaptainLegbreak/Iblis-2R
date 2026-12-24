struct IMessage_141168060
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416EBC80[];   // 0x00000001416EBC80
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_141168060
{
    const void* pVtbl;
    ~Base_141168060() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_141168060
{
    void* pData;            // 0x08
    ~Metadata_141168060() { sub_0000000140A02FE0(this); }
};

struct Message_141168060 : Base_141168060
{
    Metadata_141168060 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_141168060* pFirst;        // 0x18
    IMessage_141168060* pSecond;       // 0x20
    ~Message_141168060();
};

extern Message_141168060* const AcceptInvitationRequest_default_instance_;   // 0x0000000141D20B10

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x0000000141168060
void sub_0000000141168060(Message_141168060* pMessage)
{
    pMessage->~Message_141168060();
}

inline Message_141168060::~Message_141168060()
{
    if (this == AcceptInvitationRequest_default_instance_)
        pVtbl = g_00000001416EBC80;
    else
    {
        pVtbl = g_00000001416EBC80;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
