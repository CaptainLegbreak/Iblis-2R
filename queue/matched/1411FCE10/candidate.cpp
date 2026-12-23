// Destructor of a generated message with three owned sub-messages; the default instance owns none.
struct Owned_1411FCE10
{
    virtual void Destroy(unsigned int nFlags);
};
struct Message1411FD5E0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned long long nCached;
    Owned_1411FCE10* pFirst;
    Owned_1411FCE10* pSecond;
    Owned_1411FCE10* pThird;
};
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
extern Message1411FD5E0* ReceivedInvitationAddedNotification_default_instance_;   // 0x0000000141E0FDC8
// iblis: differs the default instance of this message; only compared by address here
extern char g_00000001417DB5C8[];   // 0x00000001417DB5C8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// 0x00000001411FCE10
void sub_00000001411FCE10(Message1411FD5E0* pThis)
{
    if (pThis == ReceivedInvitationAddedNotification_default_instance_)
        pThis->pVtbl = g_00000001417DB5C8;
    else
    {
        pThis->pVtbl = g_00000001417DB5C8;
        if (pThis->pFirst)
            pThis->pFirst->Destroy(1);
        if (pThis->pSecond)
            pThis->pSecond->Destroy(1);
        if (pThis->pThird)
            pThis->pThird->Destroy(1);
    }
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = (char*)g_000000014176C5F0;
}
