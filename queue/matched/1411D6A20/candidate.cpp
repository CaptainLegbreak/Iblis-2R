// Protobuf-style message destructor: the default instance owns no sub-messages, any other instance deletes both.
extern const char g_00000001416FA718[];   // 0x00000001416FA718
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0

struct SubMessage_1411D6A20
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Deletable_00000001406A4420
{
    const void* pVtbl;                       // 0x00
    void* pMetadata;                         // 0x08
    char _unk0x10[0x8];
    SubMessage_1411D6A20* pFirst;                 // 0x18
    SubMessage_1411D6A20* pSecond;                // 0x20
};
extern Deletable_00000001406A4420* AdvanceViewTimeRequest_default_instance_;   // 0x0000000141D20F80

// 0x00000001411D6A20
void sub_00000001411D6A20(Deletable_00000001406A4420* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != AdvanceViewTimeRequest_default_instance_)
    {
        pThis->pVtbl = g_00000001416FA718;
        if (pThis->pFirst)
            pThis->pFirst->DeletingDestructor(1);
        if (pThis->pSecond)
            pThis->pSecond->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_00000001416FA718;
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014167F0C8;
}
