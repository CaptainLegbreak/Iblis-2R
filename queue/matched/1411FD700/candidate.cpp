// Destructor of a generated message with two owned sub-messages; the default instance owns none.
struct Owned
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned* pFirst;
    Owned* pSecond;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message* ReceivedInvitationRemovedNotification_default_instance_;   // 0x0000000141E0FDD8
extern char g_00000001417DB530[];   // 0x00000001417DB530
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411FD700
void sub_00000001411FD700(Message* pThis)
{
    if (pThis == ReceivedInvitationRemovedNotification_default_instance_)
        pThis->pVtbl = g_00000001417DB530;
    else
    {
        pThis->pVtbl = g_00000001417DB530;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
