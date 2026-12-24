// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411785D0
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message1411FD5E0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411785D0* pFirst;
    Owned_1411785D0* pSecond;
    Owned_1411785D0* pThird;
};
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
extern Message1411FD5E0* ReceivedInvitationAddedNotification_default_instance_;   // 0x0000000141D20B90
extern char g_00000001416EDF38[];   // 0x00000001416EDF38
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// 0x00000001411785D0
void sub_00000001411785D0(Message1411FD5E0* pThis)
{
    if (pThis == ReceivedInvitationAddedNotification_default_instance_)
        pThis->pVtbl = g_00000001416EDF38;
    else
    {
        pThis->pVtbl = g_00000001416EDF38;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
        if (pThis->pThird)
            pThis->pThird->Destroy(1);
    }
    sub_0000000140A02FE0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014167F0C8;
}
