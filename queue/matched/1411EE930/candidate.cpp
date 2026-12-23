struct IMessage_1411EE930
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417DA638[];   // 0x00000001417DA638
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_1411EE930
{
    const void* pVtbl;
    ~Base_1411EE930() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1411EE930
{
    void* pData;            // 0x08
    ~Metadata_1411EE930() { sub_0000000140A7CCF0(this); }
};

struct Message_1411EE930 : Base_1411EE930
{
    Metadata_1411EE930 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_1411EE930* pFirst;        // 0x18
    IMessage_1411EE930* pSecond;       // 0x20
    ~Message_1411EE930();
};

struct Message_1411EECD0;
extern Message_1411EECD0* GetJoinVoiceTokenRequest_default_instance_;   // 0x0000000141E0FD00

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x00000001411EE930
void sub_00000001411EE930(Message_1411EE930* pMessage)
{
    pMessage->~Message_1411EE930();
}

inline Message_1411EE930::~Message_1411EE930()
{
    if (this == (*(Message_1411EE930* const*)&GetJoinVoiceTokenRequest_default_instance_))
        pVtbl = g_00000001417DA638;
    else
    {
        pVtbl = g_00000001417DA638;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
    }
}
