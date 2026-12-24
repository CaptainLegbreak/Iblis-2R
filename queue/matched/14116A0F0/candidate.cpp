struct IMessage_14116A0F0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416EC878[];   // 0x00000001416EC878
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Base_14116A0F0
{
    const void* pVtbl;
    ~Base_14116A0F0() { pVtbl = g_000000014167F0C8; }
};

struct Metadata_14116A0F0
{
    void* pData;            // 0x08
    ~Metadata_14116A0F0() { sub_0000000140A02FE0(this); }
};

struct Message_14116A0F0 : Base_14116A0F0
{
    Metadata_14116A0F0 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_14116A0F0* pFirst;        // 0x18
    IMessage_14116A0F0* pSecond;       // 0x20
    ~Message_14116A0F0();
};

struct Message_14116A490;
extern Message_14116A490* GetJoinVoiceTokenRequest_default_instance_;   // 0x0000000141D20B40

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x000000014116A0F0
void sub_000000014116A0F0(Message_14116A0F0* pMessage)
{
    pMessage->~Message_14116A0F0();
}

inline Message_14116A0F0::~Message_14116A0F0()
{
    if (this == (*(Message_14116A0F0* const*)&GetJoinVoiceTokenRequest_default_instance_))
        pVtbl = g_00000001416EC878;
    else
    {
        pVtbl = g_00000001416EC878;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
