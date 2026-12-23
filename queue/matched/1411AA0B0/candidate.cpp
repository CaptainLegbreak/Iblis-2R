// Destructor of a generated message: unless this is the default instance, deletes the four owned submessages; then
// destroys the members and leaves the base vtable in place.
struct Owned_1411AA0B0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct D2Object140C60CA0Strc
{
    const void* pVtbl;                  // 0x00
    char aMembers[0x18];                // 0x08
    Owned_1411AA0B0* pFirst;            // 0x20
    Owned_1411AA0B0* pSecond;           // 0x28
    Owned_1411AA0B0* pThird;            // 0x30
    Owned_1411AA0B0* pFourth;           // 0x38
};

extern const char g_00000001417CECD0[];   // 0x00000001417CECD0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern D2Object140C60CA0Strc* ChannelInvitation_default_instance_;   // 0x0000000141E0F9A8
// iblis: differs the default instance of this message, compared with the object being destroyed
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x00000001411AA0B0
void sub_00000001411AA0B0(D2Object140C60CA0Strc* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != ChannelInvitation_default_instance_)
    {
        pThis->pVtbl = g_00000001417CECD0;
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
        pThis->pVtbl = g_00000001417CECD0;
    sub_0000000140A7CCF0(&pThis->aMembers[0x0]);
    pThis->pVtbl = g_000000014176C5F0;
}
