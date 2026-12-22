// Protobuf-style message destructor: the default instance owns no sub-messages, any other instance deletes both.
extern const char g_00000001417E7C20[];   // 0x00000001417E7C20
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct SubMessage_14125AD70
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Message_14125AD70
{
    const void* pVtbl;                       // 0x00
    void* pMetadata;                         // 0x08
    char _unk0x10[0x8];
    SubMessage_14125AD70* pFirst;                 // 0x18
    SubMessage_14125AD70* pSecond;                // 0x20
};
extern Message_14125AD70* SetTypingIndicatorRequest_default_instance_;   // 0x0000000141E10198

// 0x000000014125AD70
void sub_000000014125AD70(Message_14125AD70* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != SetTypingIndicatorRequest_default_instance_)
    {
        pThis->pVtbl = g_00000001417E7C20;
        if (pThis->pFirst)
            pThis->pFirst->DeletingDestructor(1);
        if (pThis->pSecond)
            pThis->pSecond->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_00000001417E7C20;
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
}
