// Destructor of a generated message: deletes the four owned submessages unless this is the default instance, then
// destroys the members and restores the base vtable.
struct Owned_14072BD90
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
struct sub_000000014072B990_Object
{
    const void* pVtbl;
    char aMembers[0x10];
    Owned_14072BD90* pFirst;    // 0x18
    Owned_14072BD90* pSecond;   // 0x20
    Owned_14072BD90* pThird;    // 0x28
    Owned_14072BD90* pFourth;   // 0x30
};
extern const char g_000000014174C1A0[];   // 0x000000014174C1A0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern sub_000000014072B990_Object* LoadingScreenUpdated_default_instance_;   // 0x0000000141DDCDA0
// iblis: differs the default instance of this message, compared with the object being destroyed
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x000000014072BD90
void sub_000000014072BD90(sub_000000014072B990_Object* pObject)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != LoadingScreenUpdated_default_instance_)
    {
        pObject->pVtbl = g_000000014174C1A0;
        if (pObject->pFirst)
            pObject->pFirst->DeletingDestructor(1);
        if (pObject->pSecond)
            pObject->pSecond->DeletingDestructor(1);
        if (pObject->pThird)
            pObject->pThird->DeletingDestructor(1);
        if (pObject->pFourth)
            pObject->pFourth->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_000000014174C1A0;
    sub_0000000140A7CCF0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014176C5F0;
}
