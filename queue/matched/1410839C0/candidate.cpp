struct Deletable_1410839C0
{
    virtual void DeletingDtor(unsigned int nFlags);   // slot 0
};

struct Message;

struct MessageA_1410839C0
{
    const void* pVtbl;                      // 0x00
    unsigned long long tMetadata;           // 0x08
    unsigned char pad10[0x28 - 0x10];
};

struct MessageB_1410839C0
{
    const void* pVtbl;                      // 0x00
    unsigned long long tMetadata;           // 0x08
    unsigned char pad10[0x18 - 0x10];
    Deletable_1410839C0* pSub;              // 0x18
};

struct Holder_1410839C0
{
    void* p00;                              // 0x00
    MessageA_1410839C0 tA;                  // 0x08
    MessageB_1410839C0 tB;                  // 0x30
};

static Message* default_instance_;   // 0x0000000141D207F0
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// Destroys the holder's two messages, the second first: its owned sub-message (unless it is the default instance), then each one's metadata.
// 0x00000001410839C0
void sub_00000001410839C0(Holder_1410839C0* pThis)
{
    MessageB_1410839C0* pB = &pThis->tB;
    Message* pDefault = default_instance_;
    pB->pVtbl = (const char*)g_00000001416E0F88;
    if ((void*)pB != (void*)pDefault && pB->pSub)
        pB->pSub->DeletingDtor(1);
    sub_0000000140A02FE0(&pB->tMetadata);
    pB->pVtbl = g_000000014167F0C8;

    pThis->tA.pVtbl = (const char*)g_00000001416DE220;
    sub_0000000140A02FE0(&pThis->tA.tMetadata);
    pThis->tA.pVtbl = g_000000014167F0C8;
}
