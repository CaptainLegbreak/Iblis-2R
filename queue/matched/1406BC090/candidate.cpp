// Destructor of a generated message: deletes the four owned submessages unless this is the default instance, then
// destroys the members and restores the base vtable.
struct Owned_1406BC090
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
struct Message_1406BC090
{
    const void* pVtbl;
    char aMembers[0x10];
    Owned_1406BC090* pFirst;    // 0x18
    Owned_1406BC090* pSecond;   // 0x20
    Owned_1406BC090* pThird;    // 0x28
    Owned_1406BC090* pFourth;   // 0x30
};
extern const char g_000000014165F5D0[];   // 0x000000014165F5D0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern Message_1406BC090* LoadingScreenUpdated_default_instance_;   // 0x0000000141CEDB90
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x00000001406BC090
void sub_00000001406BC090(Message_1406BC090* pObject)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != LoadingScreenUpdated_default_instance_)
    {
        pObject->pVtbl = g_000000014165F5D0;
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
        pObject->pVtbl = g_000000014165F5D0;
    sub_0000000140A02FE0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014167F0C8;
}
