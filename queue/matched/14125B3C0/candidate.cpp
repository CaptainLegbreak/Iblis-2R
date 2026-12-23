// Protobuf-style message destructor: the default instance owns no sub-messages, any other instance deletes both.
extern const char g_00000001417E7F18[];   // 0x00000001417E7F18
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct SubMessage_14125B3C0
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Deletable_0000000140714120
{
    const void* pVtbl;                       // 0x00
    void* pMetadata;                         // 0x08
    char _unk0x10[0x8];
    SubMessage_14125B3C0* pFirst;                 // 0x18
    SubMessage_14125B3C0* pSecond;                // 0x20
};
extern Deletable_0000000140714120* AdvanceViewTimeRequest_default_instance_;   // 0x0000000141E101B8

// 0x000000014125B3C0
void sub_000000014125B3C0(Deletable_0000000140714120* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != AdvanceViewTimeRequest_default_instance_)
    {
        pThis->pVtbl = g_00000001417E7F18;
        if (pThis->pFirst)
            pThis->pFirst->DeletingDestructor(1);
        if (pThis->pSecond)
            pThis->pSecond->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_00000001417E7F18;
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
}
