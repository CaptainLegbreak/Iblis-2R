// 0x00000001410944D0
struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern const char g_00000001416E77F8[];   // 0x00000001416E77F8
extern const char g_00000001416E7E20[];   // 0x00000001416E7E20
void sub_00000001406B4820(void* pField);   // 0x00000001406B4820
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Inner
{
    const void* pVtbl;
    char aMetadata[0x18];   // 0x08
    Owned* pA;              // 0x20
    Owned* pB;              // 0x28
    char pad30[8];
    char aField38[8];       // 0x38
};
extern Inner* g_0000000141D20A28;   // 0x0000000141D20A28
// iblis: differs legacy source spelling; ABI-identical to the verified type

struct Outer
{
    const void* pVtbl;
    char aMetadata[0x20];   // 0x08
    Inner tInner;           // 0x28
};

// Destructor of a generated message that embeds another message: the embedded message deletes its two owned
// submessages unless it is the default instance, then both destroy their metadata.
// 0x00000001410944D0
void sub_00000001410944D0(Outer* pOuter)
{
    Inner* pInner = &pOuter->tInner;
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pInner != g_0000000141D20A28)
    {
        pInner->pVtbl = g_00000001416E7E20;
        if (pInner->pA)
            pInner->pA->DeletingDestructor(1);
        if (pInner->pB)
            pInner->pB->DeletingDestructor(1);
    }
    else
        pInner->pVtbl = g_00000001416E7E20;
    sub_00000001406B4820(pInner->aField38);
    sub_0000000140A02FE0(pInner->aMetadata);
    pInner->pVtbl = g_000000014167F0C8;
    pOuter->pVtbl = g_00000001416E77F8;
    sub_0000000140A02FE0(pOuter->aMetadata);
    pOuter->pVtbl = g_000000014167F0C8;
}
