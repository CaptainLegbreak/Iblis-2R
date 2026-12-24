// Destructor of a generated message: unless this is the default instance, deletes the four owned submessages; then
// destroys the members and leaves the base vtable in place.
struct Owned_1411259F0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct D2Object140BE5890Strc
{
    const void* pVtbl;                  // 0x00
    char aMembers[0x18];                // 0x08
    Owned_1411259F0* pFirst;            // 0x20
    Owned_1411259F0* pSecond;           // 0x28
    Owned_1411259F0* pThird;            // 0x30
    Owned_1411259F0* pFourth;           // 0x38
};

extern const char g_00000001416E16D0[];   // 0x00000001416E16D0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern D2Object140BE5890Strc* ChannelInvitation_default_instance_;   // 0x0000000141D207E8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x00000001411259F0
void sub_00000001411259F0(D2Object140BE5890Strc* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != ChannelInvitation_default_instance_)
    {
        pThis->pVtbl = g_00000001416E16D0;
        if (pThis->pFirst)
            pThis->pFirst->DeletingDestructor(1);
        if (pThis->pSecond)
            pThis->pSecond->DeletingDestructor(1);
        if (pThis->pThird)
            pThis->pThird->DeletingDestructor(1);
        if (pThis->pFourth)
            pThis->pFourth->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_00000001416E16D0;
    sub_0000000140A02FE0(&pThis->aMembers[0x0]);
    pThis->pVtbl = g_000000014167F0C8;
}
