// Destructor of a generated message: unless this is the default instance, deletes the four owned submessages; then
// destroys the members and leaves the base vtable in place.
struct Owned_141170AF0
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_141170AF0
{
    const void* pVtbl;                  // 0x00
    char aMembers[0x10];                // 0x08
    Owned_141170AF0* pFirst;            // 0x18
    Owned_141170AF0* pSecond;           // 0x20
    Owned_141170AF0* pThird;            // 0x28
    Owned_141170AF0* pFourth;           // 0x30
};

extern const char g_00000001416EBE48[];   // 0x00000001416EBE48
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Message_141170AF0* g_0000000141D20A60;   // 0x0000000141D20A60
// iblis: differs the default instance of this message, compared with the object being destroyed
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x0000000141170AF0
void sub_0000000141170AF0(Message_141170AF0* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != g_0000000141D20A60)
    {
        pThis->pVtbl = g_00000001416EBE48;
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
        pThis->pVtbl = g_00000001416EBE48;
    sub_0000000140A02FE0(&pThis->aMembers[0x0]);
    pThis->pVtbl = g_000000014167F0C8;
}
