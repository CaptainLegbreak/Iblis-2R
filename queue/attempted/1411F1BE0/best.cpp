struct IMessage_1411F1BE0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001417DA0E0[];   // 0x00000001417DA0E0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Base_1411F1BE0
{
    const void* pVtbl;
    ~Base_1411F1BE0() { pVtbl = g_000000014176C5F0; }
};

struct Metadata_1411F1BE0
{
    void* pData;            // 0x08
    ~Metadata_1411F1BE0() { sub_0000000140A7CCF0(this); }
};

void sub_0000000140724520(void* pMember);   // 0x0000000140724520

struct Field_1411F1BE0
{
    void* pData;
    ~Field_1411F1BE0() { sub_0000000140724520(this); }
};

struct Message_1411F1BE0 : Base_1411F1BE0
{
    Metadata_1411F1BE0 tMetadata;      // 0x08
    char aUnk10[0x08];          // 0x10
    IMessage_1411F1BE0* pFirst;        // 0x18
    IMessage_1411F1BE0* pSecond;       // 0x20
    IMessage_1411F1BE0* pThird;        // 0x28
    Field_1411F1BE0 tField;            // 0x30
    ~Message_1411F1BE0();
};

extern Message_1411F1BE0* const g_0000000141E0FCD8;   // 0x0000000141E0FCD8

// Message destructor: frees the two owned sub-messages unless this is the default instance, then destroys the metadata.
// 0x00000001411F1BE0
void sub_00000001411F1BE0(Message_1411F1BE0* pMessage)
{
    pMessage->~Message_1411F1BE0();
}

inline Message_1411F1BE0::~Message_1411F1BE0()
{
    if (this == g_0000000141E0FCD8)
        pVtbl = g_00000001417DA0E0;
    else
    {
        pVtbl = g_00000001417DA0E0;
        if (pFirst)
            pFirst->DeletingDestructor(1);
        if (pSecond)
            pSecond->DeletingDestructor(1);
        if (pThird)
            pThird->DeletingDestructor(1);
    }
}
