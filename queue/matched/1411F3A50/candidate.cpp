// Destructor of a generated message: unless this is the default instance, deletes the four owned submessages; then
// destroys the members and leaves the base vtable in place.
struct Owned_1411F3A50
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_1411F3A50
{
    const void* pVtbl;                  // 0x00
    char aMembers[0x10];                // 0x08
    Owned_1411F3A50* pFirst;            // 0x18
    Owned_1411F3A50* pSecond;           // 0x20
    Owned_1411F3A50* pThird;            // 0x28
    Owned_1411F3A50* pFourth;           // 0x30
};

extern const char g_00000001417DA6D0[];   // 0x00000001417DA6D0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern Message_1411F3A50* g_0000000141E0FCE0;   // 0x0000000141E0FCE0
// iblis: differs the default instance of this message, compared with the object being destroyed
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x00000001411F3A50
void sub_00000001411F3A50(Message_1411F3A50* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != g_0000000141E0FCE0)
    {
        pThis->pVtbl = g_00000001417DA6D0;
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
        pThis->pVtbl = g_00000001417DA6D0;
    sub_0000000140A7CCF0(&pThis->aMembers[0x0]);
    pThis->pVtbl = g_000000014176C5F0;
}
