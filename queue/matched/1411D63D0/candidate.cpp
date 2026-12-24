// Protobuf-style message destructor: the default instance owns no sub-messages, any other instance deletes both.
extern const char g_00000001416FA680[];   // 0x00000001416FA680
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0

struct SubMessage_1411D63D0
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Message_1411D63D0
{
    const void* pVtbl;                       // 0x00
    void* pMetadata;                         // 0x08
    char _unk0x10[0x8];
    SubMessage_1411D63D0* pFirst;                 // 0x18
    SubMessage_1411D63D0* pSecond;                // 0x20
};
extern Message_1411D63D0* SetTypingIndicatorRequest_default_instance_;   // 0x0000000141D20F60

// 0x00000001411D63D0
void sub_00000001411D63D0(Message_1411D63D0* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != SetTypingIndicatorRequest_default_instance_)
    {
        pThis->pVtbl = g_00000001416FA680;
        if (pThis->pFirst)
            pThis->pFirst->DeletingDestructor(1);
        if (pThis->pSecond)
            pThis->pSecond->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_00000001416FA680;
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014167F0C8;
}
