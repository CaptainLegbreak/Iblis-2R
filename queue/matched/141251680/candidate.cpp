// Protobuf-style message destructor: the default instance owns no sub-messages, any other instance deletes both.
extern const char g_00000001417E6480[];   // 0x00000001417E6480
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct SubDeletable_00000001412507B0
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Deletable_00000001412507B0
{
    const void* pVtbl;                       // 0x00
    void* pMetadata;                         // 0x08
    char _unk0x10[0x8];
    SubDeletable_00000001412507B0* pField;                 // 0x18
    SubDeletable_00000001412507B0* pSecond;                // 0x20
};
extern Deletable_00000001412507B0* PublishRequest_default_instance_;   // 0x0000000141E10130

// 0x0000000141251680
void sub_0000000141251680(Deletable_00000001412507B0* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != PublishRequest_default_instance_)
    {
        pThis->pVtbl = g_00000001417E6480;
        if (pThis->pField)
            pThis->pField->DeletingDestructor(1);
        if (pThis->pSecond)
            pThis->pSecond->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_00000001417E6480;
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
}
