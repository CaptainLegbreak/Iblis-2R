struct Deletable_141107D80
{
    virtual void DeletingDtor(unsigned int nFlags);   // slot 0
};

struct Message;

struct MessageA_141107D80
{
    const void* pVtbl;                      // 0x00
    unsigned long long tMetadata;           // 0x08
    unsigned char pad10[0x28 - 0x10];
};

struct MessageB_141107D80
{
    const void* pVtbl;                      // 0x00
    unsigned long long tMetadata;           // 0x08
    unsigned char pad10[0x18 - 0x10];
    Deletable_141107D80* pSub;              // 0x18
};

struct Holder_141107D80
{
    void* p00;                              // 0x00
    MessageA_141107D80 tA;                  // 0x08
    MessageB_141107D80 tB;                  // 0x30
};

static Message* default_instance_;   // 0x0000000141E0F9B8
extern const char g_00000001417CE390[];   // 0x00000001417CE390
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
// iblis: differs this unit uses the type it needs of it
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// Destroys the holder's two messages, the second first: its owned sub-message (unless it is the default instance), then each one's metadata.
// 0x0000000141107D80
void sub_0000000141107D80(Holder_141107D80* pThis)
{
    MessageB_141107D80* pB = &pThis->tB;
    Message* pDefault = default_instance_;
    pB->pVtbl = g_00000001417CE390;
    if ((void*)pB != (void*)pDefault && pB->pSub)
        pB->pSub->DeletingDtor(1);
    sub_0000000140A7CCF0(&pB->tMetadata);
    pB->pVtbl = g_000000014176C5F0;

    pThis->tA.pVtbl = (const char*)g_00000001417CBF80;
    sub_0000000140A7CCF0(&pThis->tA.tMetadata);
    pThis->tA.pVtbl = g_000000014176C5F0;
}
